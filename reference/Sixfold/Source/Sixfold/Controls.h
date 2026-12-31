#pragma once
#include "Bloom.h"
#include "Garden.h"
#include "Sound/SoundWaveProcedural.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
namespace Conservatory {
struct Run {
    TSharedPtr<const FCompositeFont> Face=Typeface();
    Match game;
    bool test=FParse::Param(FCommandLine::Get(),TEXT("BloomWalk")),ok=true,help=false,mute=false;
    double now=0,age=0;
    int frame=0;
    float held[10]={};
    FString log=TEXT("frame,event,room,x,y,yaw,phase,mark,step,split,mask,ammo,chain,score,mode,t0,t1,t2,t3,bee,ok\n");
    TWeakObjectPtr<UAudioComponent> sound;
    double stopAt=0;
    Run(){game.StartRoom(0);}
    void Fx(APlayerController* pc,int kind){
        if(mute||(test&&!FParse::Param(FCommandLine::Get(),TEXT("BloomAudio"))))return;
        if(sound.IsValid())sound->Stop();
        auto* wave=NewObject<USoundWaveProcedural>();
        wave->SetSampleRate(24000);
        wave->NumChannels=1;
        wave->Duration=.3f;
        TArray<int16> buf;
        double phase=0;
        unsigned seed=42;
        for(int i=0;i<7200;++i){
            const double t=i/24000.,u=t/.3;
            seed=1664525*seed+1013904223;
            double hiss=(seed>>16)/32768.-1;
            double hz=kind==1?180+700*u:kind==2?960-840*u:kind==3?190-115*u:kind==4?1260-90*u:780.;
            phase+=hz*Circle/24000;
            double env=std::min(1.,t*300)*std::exp(-(kind==0?120.:14.)*t)*(1.-u);
            buf.Add(int16(6700*env*(std::sin(phase)+(kind==2?.7:kind==3?.4:.08)*hiss)));
        }
        wave->QueueAudio(reinterpret_cast<const uint8*>(buf.GetData()),buf.Num()*sizeof(int16));
        sound=UGameplayStatics::SpawnSound2D(pc,wave,.55f);
        stopAt=now+.32;
    }
    void Input(APlayerController* pc,Press& p,float dt){
        now+=dt;
        if(now>stopAt&&sound.IsValid()){sound->Stop();sound.Reset();}
        auto key=[pc](FKey k){return pc->WasInputKeyJustPressed(k);};
        if(key(EKeys::H)||key(EKeys::Escape)){help=!help;return;}
        if(key(EKeys::M)){mute=!mute;if(mute&&sound.IsValid())sound->Stop();}
        if(help){if(key(EKeys::X))FPlatformMisc::RequestExit(false);return;}
        auto& m=game;
        auto& b=m.aim;
        auto old=m.mode;
        int oldMask=m.shot.mask;
        if(key(EKeys::V))m.Rewind();
        if(key(EKeys::F))m.speed=m.speed==.25?.5:m.speed==.5?1.:.25;
        bool click=key(EKeys::LeftMouseButton);
        bool action=key(EKeys::SpaceBar)||key(EKeys::Enter)||(click&&Box{933,584,298,66}.Has(p.MX,p.MY));
        if(key(EKeys::R)&&m.mode==Miss){m.Retry();return;}
        if(!m.replay&&m.mode<Miss){
            if(m.mode==Ready&&key(EKeys::Tab))m.assist=!m.assist;
            if(m.mode==Ready&&key(EKeys::C))b.yaw=0;
            if(m.mode==Ready&&p.MX>0&&p.MX<883&&p.MY<650&&pc->IsInputKeyDown(EKeys::RightMouseButton))
                b.PointAt(WorldPoint(p.MX,p.MY));
            auto repeat=[&](int i,FKey k){
                if(key(k)){held[i]=.29f;return 1;}
                if(pc->IsInputKeyDown(k)&&(held[i]-=dt)<=0){held[i]=.079f;return 1;}
                return 0;
            };
            Aim was=b;
            b.Move(repeat(0,EKeys::D)-repeat(1,EKeys::A),repeat(2,EKeys::S)-repeat(3,EKeys::W));
            if(m.mode==Ready){
                b.Turn(repeat(4,EKeys::E)-repeat(5,EKeys::Q));
                b.mark=std::clamp(b.mark+repeat(6,EKeys::Right)-repeat(7,EKeys::Left),4,56);
                b.yaw=std::clamp(b.yaw+repeat(8,EKeys::Down)-repeat(9,EKeys::Up),-24.,24.);
            }
            if(was.x!=b.x||was.y!=b.y||was.phase!=b.phase||was.mark!=b.mark||was.yaw!=b.yaw)Fx(pc,0);
        }
        if(action||(click&&p.MX>=0&&p.MX<883&&p.MY>=0&&p.MY<650))m.Main();
        m.Advance(dt);
        if(old!=m.mode){
            age=0;
            if(m.mode!=Ready)Fx(pc,m.mode==Flight?1:m.mode==Blooming?2:m.mode==Miss?3:m.mode>=Clear?4:0);
        }else{
            age+=dt;
            if(m.mode==Blooming&&m.shot.mask!=oldMask)Fx(pc,(m.shot.mask&16)?3:0);
        }
    }
};
}
