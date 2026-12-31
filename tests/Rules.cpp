#include "../reference/Sixfold/Source/Sixfold/Bloom.h"
#include <iostream>
using namespace Conservatory;
int n=0,errors=0;
void check(bool b,const char* label){++n;if(!b){if(++errors<12)std::cout<<"FAIL "<<label<<"\n";}}
Shot run(Aim a){
    Shot q{};q.line=a;
    for(int i=0;i<a.mark;i++)q.Tick();
    q.Burst();
    for(int j=0;j<7;j++)q.Tick();
    return q;
}
int main(int argc,char**){
    Aim a;
    check(Touch({-2,5},{2,5})&&!Touch({-2,5.001},{2,5.001})&&Touch({5,0},{5,0}),"tangency");
    check(run(a).mask==(argc>1?31:15),"baseline");
    a.phase=-1;check(run(a).mask==31&&!run(a).Safe(),"friendly fire");
    a.phase=0;a.mark=29;
    auto q=run(a);check(q.mask==15,"crossing");
    int endMask=0;
    for(int j=0;j<5;j++)for(int i=0;i<6;i++)for(int t=30;t<=36;t++)
        if((q.Needle(i,t)-Insect(0,j,t)).norm()<=25)endMask|=1<<j;
    check(endMask==7,"endpoint control");
    Shot b;
    check(!b.Burst(),"early");
    for(int i=0;i<30;i++)b.Tick();
    check(b.Burst()&&!b.Burst(),"double");
    for(int i=0;i<7;i++){check(!b.done,"active");b.Tick();}
    b.Tick();check(b.done&&b.step==37&&b.Count()==4&&!b.Burst(),"expiry and deduplication");
    int expected[]={6,1,0},rays=0;
    for(int room=0;room<3;room++){
        int safe=0;
        for(int off=room==2?-12:0;off<=(room==2?12:0);off++)
        for(int step=4;step<=56;step++)for(int p=-10;p<10;p++){
            Aim plan{room,10,88+off,p,step};
            Shot h=run(plan);
            if(!off&&h.Safe())safe++;
            int oracle=0;
            for(int i=0;i<6;i++)for(int j=0;j<5;j++){
                Pt x=h.Needle(i,step)-Insect(room,j,step),y=h.Needle(i,step+7)-Insect(room,j,step+7);
                if(Touch(x,y))oracle|=1<<j;
                ++rays;
            }
            check(oracle==h.mask,"seven segments vs chord");
        }
        std::cout<<"Room "<<room+1<<" safe="<<safe<<"\n";check(safe==expected[room],"solutions");
    }
    auto old=run(Aim{2,10,88,0,32});
    check(old.mask==9&&old.contact[0]==36&&old.contact[3]==36,"old line, two strikes");
    check(run(Aim{2,10,92,-4,32}).mask==15,"shifted safe");
    Aim aim;aim.PointAt({100,88});check(aim.yaw==0,"pointer horizontal");
    aim.PointAt({10,100});check(aim.yaw==24,"pointer clamp");
    Match m;m.StartRoom(0);
    auto fire=[&](){m.Main();m.Advance(4);check(m.mode==Locked,"stop");m.Main();m.Advance(1);};
    fire();check(m.mode==Miss&&m.shot.mask==31&&m.score==0,"bee first");
    m.Rewind();m.Advance(1);check(m.review==8&&m.ammo==3,"rewind");m.Rewind();
    m.Main();m.aim.Turn(1);fire();check(m.mode==Clear,"retry");m.Main();m.aim.mark-=2;m.aim.Turn(-2);fire();
    check(m.mode==Clear&&m.chain==2,"chain");m.Main();m.aim.Move(0,4);m.aim.Turn(-4);fire();
    check(m.mode==Finale&&m.score==1900,"finish");
    m.Main();m.assist=false;for(int i=0;i<4;i++){m.Main();m.Advance(4);check(m.mode==Miss,"timeout");if(i<3)m.Main();}
    check(m.ammo==0,"empty");m.Main();check(m.ammo==4&&m.mode==Ready,"reload");
    std::cout<<"orbits="<<rays<<" checks="<<n<<" errors="<<errors<<"\n";return errors?2:0;
}
