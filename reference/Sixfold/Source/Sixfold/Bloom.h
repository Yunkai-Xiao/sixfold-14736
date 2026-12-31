#pragma once
#include "Botany.h"
namespace Conservatory {
// Both centres move linearly during a tick. Work in the target's frame.
inline bool Touch(Pt a,Pt b){
    const Pt v=b-a;
    const double u=v.norm()>0?std::clamp(-a.dot(v)/v.norm(),0.,1.):0.;
    return (a+v*u).norm()<=25.;
}
struct Shot {
    Aim line;
    int step=0,split=0,mask=0;
    int contact[5]={};
    bool done=false;
    bool Burst(){
        if(split||step<4||step>56||done)return false;
        split=step;
        return true;
    }
    int Count()const{return (mask&1)+((mask>>1)&1)+((mask>>2)&1)+((mask>>3)&1);}
    bool Safe()const{return done&&mask==15;}
    Pt Needle(int i,double t)const{
        return line.Position(split)+Unit(line.Spin(split)+60*i)*((t-split)*11);
    }
    void Tick(){
        if(done)return;
        ++step;
        if(!split){done=step>56;return;}
        for(int j=0;j<5;j++){
            if(mask&(1<<j))continue;
            for(int i=0;i<6;i++){
                if(Touch(Needle(i,step-1)-Insect(line.room,j,step-1),
                         Needle(i,step)-Insect(line.room,j,step))){
                    contact[j]=step;
                    mask|=1<<j;
                    break;
                }
            }
        }
        // Wait for all six needles to expire. A bee hit overrides even a prior fourth kill.
        done=step>=split+7;
    }
};
enum Mode { Ready, Flight, Locked, Blooming, Miss, Clear, Finale };
struct Match {
    Aim aim;
    Shot shot,previous;
    Mode mode=Ready;
    bool assist=true,replay=false;
    int ammo=4,chain=0,score=0,attempt=0;
    double clock=0,review=0,speed=.5;
    bool HasResult()const{return mode>=Miss;}
    void StartRoom(int n){
        aim= Aim{};aim.room=n;aim.phase=n==0?-1:n==1?2:0;aim.mark=n==0?30:32;
        mode=Ready;ammo=4;shot={};previous={};attempt=0;
        replay=false;clock=0;
    }
    void Retry(){
        if(mode!=Miss)return;
        if(!ammo){ammo=4;chain=0;}
        mode=Ready;replay=false;clock=0;shot={};
    }
    void Main(){
        if(replay){replay=false;return;}
        if(mode==Miss){Retry();return;}
        if(mode==Clear){StartRoom(aim.room+1);return;}
        if(mode==Finale){*this=Match{};StartRoom(0);return;}
        if(mode==Ready){
            shot={};shot.line=aim;mode=Flight;--ammo;++attempt;clock=0;
        }else if((mode==Flight||mode==Locked)&&shot.Burst()){mode=Blooming;clock=0;}
    }
    void Rewind(){
        if(!previous.done||(mode!=Ready&&!HasResult()))return;
        replay=!replay;review=0;
    }
    void Advance(double dt){
        if(replay){review=std::fmod(review+dt*speed*16,previous.step+9.);return;}
        if(mode!=Flight&&mode!=Blooming)return;
        clock+=dt*(mode==Flight?16:9);
        while(clock>=1){
            clock-=1;
            shot.Tick();
            if(shot.done){
                previous=shot;clock=0;
                if(shot.Safe()){
                    ++chain;score+=400+50*ammo+100*(chain-1);
                    mode=aim.room==2?Finale:Clear;
                }else{mode=Miss;chain=0;}
                break;
            }
            if(mode==Flight&&assist&&shot.step==aim.mark){mode=Locked;clock=0;break;}
        }
    }
};
}
