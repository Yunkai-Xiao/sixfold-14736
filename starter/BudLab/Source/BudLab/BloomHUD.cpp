#include "BloomHUD.h"
#include "Garden.h"
namespace Conservatory {
struct Run{
    TSharedPtr<const FCompositeFont> Face=Typeface();
    Aim line;
    int frame=0;
    bool test=FParse::Param(FCommandLine::Get(),TEXT("BloomWalk")),request=false;
    double now=0;
};
}
void ABloomHUD::DrawHUD(){
    Super::DrawHUD();
    using namespace Conservatory;
    auto* pc=GetOwningPlayerController();
    if(!Canvas||!pc||!Canvas->SizeX||!Canvas->SizeY)return;
    if(!Session){Session=MakeShared<Run>();Setup(pc,Session->test);}
    if(!Load(Prints)){FPlatformMisc::RequestExitWithStatus(false,3);return;}
    auto& d=*Session;
    Press p(*this,Canvas,Prints,d.Face);
    auto& line=d.line;
    auto key=[pc](FKey k){return int(pc->WasInputKeyJustPressed(k));};
    d.now+=GetWorld()->GetDeltaSeconds();
    line.Move(key(EKeys::D)-key(EKeys::A),key(EKeys::S)-key(EKeys::W));
    line.Turn(key(EKeys::E)-key(EKeys::Q));
    float px=0,py=0;
    if(pc->GetMousePosition(px,py)&&pc->IsInputKeyDown(EKeys::RightMouseButton)){
        p.Mouse(px,py);line.PointAt(WorldPoint(p.MX,p.MY));
    }
    if(key(EKeys::Escape))FPlatformMisc::RequestExit(false);
    if(key(EKeys::SpaceBar))d.request=true; // TODO: launch and split, contact, score, advance.
    Field(p,line,std::fmod(d.now*12,52.),d.now);
    GuideLine(p,line);
    Sprite(p,4,line.Position(0),37,37,float(line.Spin(0)));
    p.T(TEXT("育苗室   /   起始工程"),1082,83,24,Gold);
    p.T(FString::Printf(TEXT("发射点   %d , %d"),line.x,line.y),1082,186,22);
    p.T(FString::Printf(TEXT("角度档   %+d"),line.phase),1082,240,22);
    p.T(TEXT("分裂与伤害尚未实现"),1082,385,20,Reed);
    p.T(d.request?TEXT("已接收开火输入"):TEXT("空格试发"),1082,561,22,Teal);
    p.T(TEXT("WASD  移动       右键  瞄准       Q / E  调角度       ESC  退出"),442,682,19);
    if(d.test){
        int t=d.frame++;
        if(t==9||t==10)Send(pc,EKeys::S,t==9);
        if(t==13||t==14)Send(pc,EKeys::Q,t==13);
        if(t==17||t==18)Send(pc,EKeys::SpaceBar,t==17);
        if(t==22)Snap(TEXT("Starter"));
        if(t==28)Finish(FString::Printf(TEXT("S,Q,Fire,%d,%d,%d\n"),line.y,line.phase,int(d.request)),
            line.y==89&&line.phase==-1&&d.request,TEXT("BudLab"));
    }
}
