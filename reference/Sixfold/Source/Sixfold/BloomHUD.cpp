#include "BloomHUD.h"
#include "View.h"
#include "Walk.h"
void ABloomHUD::DrawHUD(){
    Super::DrawHUD();
    using namespace Conservatory;
    auto* pc=GetOwningPlayerController();
    if(!pc||!Canvas||!Canvas->SizeX||!Canvas->SizeY)return;
    if(!Session){Session=MakeShared<Run>();Setup(pc,Session->test);}
    if(!Load(Prints)){FPlatformMisc::RequestExitWithStatus(false,3);return;}
    auto& d=*Session;
    Press p(*this,Canvas,Prints,d.Face);
    float px=0,py=0;
    if(!d.test&&pc->GetMousePosition(px,py))p.Mouse(px,py);
    d.Input(pc,p,d.test?1.f/30:FMath::Min(.1f,GetWorld()->GetDeltaSeconds()));
    Render(p,d);
    if(d.test)Walk(pc,d);
}
