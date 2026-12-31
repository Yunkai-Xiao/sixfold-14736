#pragma once
namespace Conservatory {
// Only use controller events. The live model determines every shot and score.
inline void Walk(APlayerController* pc,Run& d){
    int f=d.frame++-12;
    if(f<0)return;
    static const bool film=FParse::Param(FCommandLine::Get(),TEXT("BloomFilm"));
    if(film&&f<896)Snap(FString::Printf(TEXT("Shot-%04d"),f));
    auto& m=d.game;
    auto tap=[&](int k,FKey key){
        if(f==k||f==k+1)Send(pc,key,f==k);
    };
    auto snap=[&](int k,const TCHAR* name,bool pass){
        if(f!=k)return;
        d.ok&=pass;
        auto& b=m.aim;auto& q=m.shot;
        d.log+=FString::Printf(TEXT("%d,%s,%d,%d,%d,%.0f,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n"),
            f,name,b.room+1,m.mode==Ready?b.x:q.line.x,m.mode==Ready?b.y:q.line.y,b.yaw,b.phase,b.mark,q.step,q.split,q.mask,m.ammo,m.chain,m.score,
            int(m.mode),q.contact[0],q.contact[1],q.contact[2],q.contact[3],q.contact[4],int(pass));
        if(!film)Snap(name);
    };
    auto fire=[&](int k){tap(k,EKeys::SpaceBar);};
    snap(2,TEXT("Opening"),m.mode==Ready&&m.aim.phase==-1);
    tap(5,EKeys::H);snap(9,TEXT("Guide"),d.help);tap(12,EKeys::H);
    fire(18);snap(46,TEXT("Flying"),m.mode==Flight);
    snap(80,TEXT("Marked"),m.mode==Locked&&m.shot.step==30);
    fire(84);snap(98,TEXT("Splitting"),m.mode==Blooming);
    snap(114,TEXT("Friendly"),m.mode==Miss&&m.shot.mask==31&&m.ammo==3);
    tap(120,EKeys::V);tap(123,EKeys::F);
    snap(181,TEXT("Replay"),m.replay&&m.speed==1&&m.review>31);
    tap(189,EKeys::V);tap(193,EKeys::R);tap(197,EKeys::E);
    snap(201,TEXT("Fixed"),m.mode==Ready&&m.aim.phase==0);
    fire(206);fire(267);
    snap(298,TEXT("First"),m.mode==Clear&&m.score==500&&m.shot.mask==15);
    tap(302,EKeys::Enter);
    tap(305,EKeys::Left);tap(308,EKeys::Left);
    tap(311,EKeys::Q);tap(314,EKeys::Q);
    fire(317);fire(376);
    snap(403,TEXT("Second"),m.mode==Clear&&m.score==1150&&m.chain==2);
    fire(408);fire(413);fire(477);
    snap(505,TEXT("OldLine"),m.mode==Miss&&m.shot.mask==9&&m.shot.contact[0]==36&&m.shot.contact[3]==36);
    tap(509,EKeys::R);
    for(int i=0;i<4;i++){tap(514+4*i,EKeys::S);tap(533+4*i,EKeys::Q);}
    snap(550,TEXT("Shifted"),m.aim.y==92&&m.aim.phase==-4);
    fire(554);tap(571,EKeys::W);fire(621);
    snap(651,TEXT("Final"),m.mode==Finale&&m.shot.mask==15&&m.score==1650&&m.shot.line.y==92&&m.aim.y==91);
    fire(658);tap(664,EKeys::Tab);fire(672);
    snap(784,TEXT("Late"),!m.assist&&m.mode==Miss&&!m.shot.split);
    tap(789,EKeys::R);tap(794,EKeys::E);fire(800);fire(857);
    snap(887,TEXT("Manual"),m.mode==Clear&&m.shot.split==30);
    if(f==896)Finish(d.log,d.ok,TEXT("Sixfold"));
}
}
