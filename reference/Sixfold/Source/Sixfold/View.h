#pragma once
#include "Controls.h"
namespace Conservatory {
inline void Render(Press& p,Run& d){
    auto& m=d.game;
    const auto& q=m.replay?m.previous:m.shot;
    const auto& b=m.replay?q.line:m.aim;
    const auto& launch=m.mode==Ready&&!m.replay?b:q.line;
    const bool ready=!m.replay&&m.mode==Ready,locked=!m.replay&&m.mode==Locked;
    const double t=m.replay?std::min(m.review,double(q.step)):q.step+m.clock;
    int mask=0,hits=0;
    for(int j=0;j<5;j++)if(q.contact[j]&&t>=q.contact[j]){mask|=1<<j;if(j<4)++hits;}
    Field(p,b,t,d.now,mask);
    if(ready||locked){
        GuideLine(p,launch);
        const Pt center=launch.Position(b.mark);
        for(int i=0;i<6;++i){
            Pt u=Unit(b.Spin(b.mark)+60*i);
            for(int k=1;k<=18;k++){
                Pt z=center+u*(k*4.);
                if(X(z)<18||X(z)>872||Y(z)<22||Y(z)>641)break;
                Sprite(p,7,z,locked?7:5,locked?7:5,0,locked?.94f:.65f,Teal);
            }
            Sprite(p,5,center+u*9,28,12,float(b.Spin(b.mark)+60*i),.95f);
        }
    }
    if(ready&&(Y(b.Position(b.mark))<24||Y(b.Position(b.mark))>628)){
        p.B(300,69,304,38,0x071719,.94f);
        p.T(TEXT("标记在场外，请缩短定位步数"),452,88,17,Peach);
    }
    if(!ready){
        bool burst=q.split&&t>=q.split;
        double head=burst?q.split:t;
        for(int j=1;j<=16;j++){
            if(head>j*.25)Sprite(p,7,launch.Position(head-j*.25),10,10,0,(17-j)*.04f,Gold);
        }
        if(!burst&&t<=56)Sprite(p,4,launch.Position(t),57,57,float(b.Spin(t)));
        if(burst){
            const double dt=t-q.split;
            float size=float(16+dt*24);
            Sprite(p,6,launch.Position(q.split),size,size,float(dt*21),float(.88-dt*.12),Gold);
            for(int i=0;i<6;i++){
                const float ang=float(b.Spin(q.split)+i*60);
                for(int z=1;z<=16;z++)if(dt>z*.14)
                    Sprite(p,5,q.Needle(i,t-z*.14),28,6,ang,.028f*(17-z));
                if(dt<7)Sprite(p,5,q.Needle(i,t),44,18,ang);
            }
        }
    }
    for(int j=0;j<5;j++)if(mask&(1<<j)){
        auto v=Insect(b.room,j,q.contact[j]);
        const int col=j==4?Peach:Teal;
        float pop=FMath::Min(1.f,float((t-q.contact[j])*.18+(m.HasResult()&&!m.replay?d.age*1.5:0)));
        for(int i=0;i<10;i++)Sprite(p,9,v+Unit(36*i)*(4+13*pop),7,14,90+36*i,1-pop,col);
        Sprite(p,6,v,41,41,0,.85f,col);
        p.T(j==4?TEXT("误伤"):TEXT("+1"),X(v),Y(v),18,col,true,true);
    }
    // Never paint fragments over the instrument panel or footer.
    p.Pic(0,883,0,397,720,1,0,883.f/1280,0,397.f/1280,1);
    p.Pic(0,0,654,883,66,1,0,0,654.f/720,883.f/1280,66.f/720);
    auto label=[&](const FString& str,int y,int size,int color=Ivory,bool heavy=false){p.T(str,1082,y,size,color,true,heavy);};
    const TCHAR* rooms[]={TEXT("晨露温室"),TEXT("逆风花廊"),TEXT("暮色兰庭")};
    p.Pic(8,944,47,54,54,1,float(6*d.now));
    p.T(TEXT("一发开六瓣"),1105,72,33,Ivory,true,true);
    label(FString::Printf(TEXT("第 %d / 3 室     %s"),b.room+1,rooms[b.room]),110,17,Gold);
    label(TEXT("一击命中四虫，保护蜜蜂"),162,21,Ivory,true);
    for(int i=0;i<5;i++){
        int x=968+55*i;
        p.Pic(6,x-24,182,48,48,.83f,0,0,0,1,1,i==4?Gold:Reed);
        if(mask&(1<<i))p.T(i==4?TEXT("伤"):TEXT("中"),x,206,20,i==4?Peach:Teal,true,true);
        else p.Pic(i==4?3:2,x-21,185,42,42);
    }
    p.T(TEXT("种荚"),945,257,17,Reed,false);
    for(int i=0;i<4;i++)p.Pic(4,986+i*25,244,26,26,i<m.ammo?1:.19f);
    p.T(FString::Printf(TEXT("%d 连中"),m.chain),1155,257,18,Gold);
    p.T(FString::Printf(TEXT("积分   %04d"),m.score),1082,282,14,Reed);
    auto stat=[&](int y,const TCHAR* name,const FString& value,const TCHAR* key){
        p.T(name,941,y,17,Reed,false);
        p.T(value,1094,y,19,Ivory,true,true);
        p.T(key,1183,y,15,Gold);
    };
    stat(329,ready||m.replay?TEXT("发射点"):TEXT("当前位置"),FString::Printf(TEXT("%d , %d"),b.x,b.y),TEXT("WASD"));
    stat(366,TEXT("瞄准"),FString::Printf(TEXT("%+.0f°"),b.yaw),TEXT("右键"));
    stat(403,TEXT("偏角档"),FString::Printf(TEXT("%+d"),b.phase),TEXT("Q   E"));
    if(q.split&&t>=q.split)stat(440,TEXT("分裂步"),FString::Printf(TEXT("%02d"),q.split),TEXT("已触发"));
    else stat(440,m.assist?TEXT("定位步"):TEXT("自由飞行"),FString::Printf(TEXT("%02d / %02d"),int(t),b.mark),TEXT("←   →"));
    p.B(942,464,280,5,0x32514b);p.B(942,464,float(FMath::Min(t,56.)*5),5,Teal);
    p.B(941+b.mark*5,460,3,13,Gold);
    FString status,tip,action;
    int col=Gold;
    if(m.replay){
        status=FString::Printf(TEXT("回放   × %.2f"),m.speed);tip=TEXT("F  调速      V  返回");action=TEXT("停止回放");
    }else if(ready){
        status=m.assist?TEXT("定位模式"):TEXT("自由模式");
        tip=m.assist?TEXT("飞到标记处会暂停，再按发射键"):TEXT("飞行中再次按下，手动分裂");
        if(b.room==1&&b.mark!=30)tip=TEXT("虫群提前到达，试着提前两步");
        else if(m.attempt>0&&m.previous.mask==31)tip=TEXT("试着把偏角调高一档");
        else if(b.room==2&&b.y==88)tip=m.attempt>=3?TEXT("从 (10,92) 水平发射，偏角 -4"):TEXT("向下换线，再逆时针旋转");
        action=TEXT("发射种荚");
    }else if(m.mode==Flight){
        status=TEXT("种荚飞行中");tip=TEXT("每步转动 3°，最晚第 56 步");action=TEXT("提前分裂");
    }else if(locked){
        status=TEXT("已到分裂点");tip=TEXT("沿六道光线射出花刺");action=TEXT("开六瓣");
    }else if(m.mode==Blooming){
        status=TEXT("花刺散开");tip=TEXT("花刺能穿透多个目标");action=TEXT("判定中");
    }else if(m.mode==Miss){
        col=Peach;
        status=mask&16?TEXT("误伤了蜜蜂"):!q.split?TEXT("种荚飞出花房"):FString::Printf(TEXT("命中 %d / 4"),hits);
        tip=b.room==1?TEXT("试试第 30 步，偏角归零"):mask==31?TEXT("四虫全中！偏角加一档试试"):TEXT("V 回看弹道，找出偏差");
        action=m.ammo?TEXT("调整再试"):TEXT("重新装填");
    }else{
        col=Teal;status=m.mode==Finale?TEXT("三室盛放"):TEXT("一发四中");
        tip=FString::Printf(TEXT("蜜蜂安全     得分  %d"),m.score);
        action=m.mode==Finale?TEXT("再玩一轮"):TEXT("进入下一室");
        for(int i=0;i<37;i++){
            float y=FMath::Fmod(float(d.age*61+i*137),640.f);
            p.Pic(9,45+(i*173)%790,y,9,16,.8f,float(i*14+d.now*66),0,0,1,1,i%2?Gold:Teal);
        }
    }
    label(status,521,25,col,true);label(tip,560,16);
    bool hover=Box{933,584,298,66}.Has(p.MX,p.MY);
    p.B(941,591,282,55,hover?Ivory:col);p.B(946,596,272,45,0x0e2c2d);
    label(FString(TEXT("空格   /   "))+action,618,20,hover?Ivory:col,true);
    label(TEXT("H  玩法与暂停       ESC  菜单"),666,14,Reed);
    p.T(TEXT("左键 / 空格  发射与分裂      Tab  切换模式      V  回放      R  重试      C  水平瞄准"),441,682,17,Ivory);
    if(d.help){
        p.B(0,0,1280,720,0x03151a,.84f);p.B(308,90,664,540,Gold);p.B(310,92,660,536,0x102d30);
        p.Pic(8,596,108,88,88);
        p.T(d.mute?TEXT("花房手册  /  静音"):TEXT("花房手册"),640,222,32,Gold,true,true);
        const TCHAR* tips[]={
            TEXT("走位和瞄准后，发射一颗自转的种荚。再按一次，六刺齐发。"),
            TEXT("同一发击中四只红甲虫才过关。碰到金蜂，即使全中也失败。"),
            TEXT("WASD  移动     按住鼠标右键或上下键瞄准     C  恢复水平"),
            TEXT("Q / E  每档旋转 3°     左右键  改定位步数     Tab  切换手动"),
            TEXT("定位时可以提前分裂。第 4 步开始可分裂，第 56 步为最后机会。"),
            TEXT("V  回看上一发     F  切换慢放速度     R  重试     M  切换音效"),
            TEXT("H / Esc  继续游戏                              X  退出游戏")};
        for(int j=0;j<7;j++)p.T(tips[j],640,282+j*47,18,j==6?Gold:Ivory);
    }
}
}
