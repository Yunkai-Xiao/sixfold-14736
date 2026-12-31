"""Independent audit of the recorded outcomes. No Unreal runtime required."""
import csv, math, sys
from pathlib import Path
def audit(filename, wrong=False):
    lines = filename.read_text(encoding="utf-8-sig").splitlines()
    if len(lines)!=17 or lines[-1]!="PASS,Sixfold":
        raise ValueError("Incomplete walk")
    rows = {r["event"]:r for r in csv.DictReader(lines[:-1])}
    expected = dict(Friendly=31, First=15, Second=15, OldLine=9, Final=15, Manual=15)
    if wrong:
        expected["Friendly"]=15
    for key, bits in expected.items():
        r=rows[key]
        t,p,x,y,d=[int(r[k]) for k in ("split","phase","x","y","room")]
        if float(r["yaw"])!=0: raise ValueError("Expected horizontal firing")
        mask=0
        for j,(cx,cy,vx,vy) in enumerate([(155,88,-.57,.35),(127.5,135.63,.35,-.68),(55,88,-.18,.45),(124,46.43,.31,.75),(79,139,0,0)]):
            h=t-35+[0,5,11][d-1]
            u=x+3*t-cx-vx*h
            v=y-cy-vy*h
            hit=0
            for k in range(6):
                ang=math.radians(3*(t-30+p)+60*k)
                a,b=11*math.cos(ang)-vx,11*math.sin(ang)-vy
                # First circle entry along the relative ray via quadratic roots.
                A=a*a+b*b
                B=a*u+b*v
                C=u*u+v*v-25
                D=B*B-A*C
                if D<0: continue
                root=(-B-math.sqrt(D))/A
                if C<=0: root=0
                if 0<=root<=7:
                    when=t+max(1,math.ceil(root-1e-10))
                    hit=min(when,hit or when)
            if hit: mask |= 1<<j
            if int(r[("t0","t1","t2","t3","bee")[j]])!=hit:
                raise ValueError(f"{key} contact {j}")
        if mask!=bits or int(r["mask"])!=bits: raise ValueError(key+" mask")
        print(key,mask,"OK")
    if rows["Final"]["score"]!="1650" or any(r["ok"]!="1" for r in rows.values()):raise ValueError("state")
if __name__=="__main__":
    files=[Path(x) for x in sys.argv[1:] if x!="--negative"]
    try: audit(files[0] if files else Path(__file__).resolve().parents[1]/"evidence/Walk.csv","--negative" in sys.argv)
    except ValueError as err:print("FAIL",err);sys.exit(2)

