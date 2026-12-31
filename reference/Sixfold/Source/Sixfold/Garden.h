#pragma once
#include "Botany.h"
#include "Bridge.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Misc/FileHelper.h"
namespace Conservatory {
constexpr int Ivory=0xfff5ce,Peach=0xff867b,Reed=0x93bdb0;
constexpr double Scale=3.55;
inline float X(Pt v){return float(452+(v.x-100)*Scale);}
inline float Y(Pt v){return float(348+(v.y-88)*Scale);}
inline Pt WorldPoint(float x,float y){return {100+(x-452)/Scale,88+(y-348)/Scale};}
inline void Sprite(Press& p,int id,Pt pos,float width,float h,float rotation=0,float alpha=1,int color=0xffffff){
    p.Pic(id,X(pos)-width/2,Y(pos)-h/2,width,h,alpha,rotation,0,0,1,1,color);
}
inline void Field(Press& p,const Aim& plan,double time,double now,int mask=0){
    p.Pic(0,0,0,1280,720);
    if(plan.room==1)p.B(0,0,883,654,0x3968bc,.115f);
    if(plan.room==2)p.B(0,0,883,654,0x9d347d,.13f);
    for(int i=0;i<32;++i){
        double k=now*.38+i*4.18;
        p.Pic(7,437+float(355*std::cos(k*.34+i)),333+float(276*std::sin(k*.49+i)),8,8,float(.4+.32*std::cos(k*4)),0,0,0,1,1,Gold);
    }
    for(int i=0;i<5;i++){
        if(mask&(1<<i))continue;
        Pt v=Insect(plan.room,i,time);
        const bool bee=i==4;
        if(!bee){
            for(int j=1;j<=6;j++)Sprite(p,7,Insect(plan.room,i,time+2*j),4,4,0,.6f,Peach);
        }
        const float flutter=float(std::sin(10*now+i));
        Sprite(p,6,v,bee?64:49,bee?64:49,float(25*now),bee?.9f:.56f,bee?Gold:Peach);
        Sprite(p,bee?3:2,v,bee?62:54,(bee?62:54)+flutter*3,
               float((bee?-18:std::atan2((Insect(plan.room,i,1)-Insect(plan.room,i,0)).y,(Insect(plan.room,i,1)-Insect(plan.room,i,0)).x)*360/Circle)+flutter*5));
        if(bee)p.T(TEXT("保护"),X(v),Y(v)+42,15,Gold,true,true);
    }
    Sprite(p,1,plan.Position(0),88,88,float(plan.yaw));
}
inline void GuideLine(Press& p,const Aim& line){
    for(int i=4;i<line.mark;i+=2)Sprite(p,7,line.Position(i),6,6,0,.78f,Teal);
    Sprite(p,6,line.Position(line.mark),44,44,float(line.Spin(line.mark)),.9f,Teal);
}
inline void Send(APlayerController* pc,FKey key,bool down){
    pc->InputKey(FInputKeyEventArgs(nullptr,FInputDeviceId::CreateFromInternalId(0),key,
        down?IE_Pressed:IE_Released,down?1.f:0.f,false,FPlatformTime::Cycles64()));
}
inline void Snap(const FString& name){
    FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(name+TEXT(".png"))),false,false);
}
inline void Finish(const FString& log,bool pass,const FString& name){
    bool ok=FFileHelper::SaveStringToFile(log+(pass?TEXT("PASS,"):TEXT("FAIL,"))+name+TEXT("\n"),
        *(FPaths::ProjectSavedDir()/TEXT("Walk.csv")),FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
    FPlatformMisc::RequestExitWithStatus(false,ok&&pass?0:4);
}
inline void Setup(APlayerController* pc,bool test){
    pc->bShowMouseCursor=!test;
    FInputModeGameAndUI input;
    input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock).SetHideCursorDuringCapture(false);
    pc->SetInputMode(input);
}
}

