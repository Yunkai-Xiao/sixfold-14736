"""Turn a fresh Walk.ps1 -Film output directory into a silent H.264 preview."""
from pathlib import Path
import sys, hashlib
import av
from PIL import Image
def make(base, out):
    if out.exists():
        raise FileExistsError(out)
    lines=(base/'Walk.csv').read_text(encoding='utf8').splitlines()
    assert lines[-1]=='PASS,Sixfold' and len(lines)==17
    out.parent.mkdir(parents=True,exist_ok=True)
    unique=set()
    with av.open(str(out), "w", options={"movflags":"+faststart"}) as dst:
        enc=dst.add_stream("libx264", rate=30)
        enc.width,enc.height,enc.pix_fmt=1280,720,"yuv420p"
        enc.options={"crf":"16","preset":"medium","threads":"4","g":"60"}
        for i in range(896):
            p=base / f"Shot-{i:04d}.png"
            unique.add(hashlib.sha256(p.read_bytes()).digest())
            with Image.open(p) as im:
                assert im.size == (1280,720)
                frame=av.VideoFrame.from_image(im.convert("RGB"))
            frame.pts=i
            for packet in enc.encode(frame):
                dst.mux(packet)
        for packet in enc.encode():
            dst.mux(packet)
    with av.open(str(out)) as src:
        assert len(src.streams.audio)==0
        st=src.streams.video[0]
        assert st.average_rate == 30 and st.time_base*st.duration*30==896
        count=0
        for frame in src.decode(video=0):
            assert frame.pts*frame.time_base*30==count and (frame.width,frame.height)==(1280,720)
            count+=1
        assert count==896
    print("MP4",count,"frames 30 fps, source hashes",len(unique),"bytes",out.stat().st_size)
if __name__=="__main__":
    make(Path(sys.argv[1]).resolve(),Path(sys.argv[2]).resolve())
