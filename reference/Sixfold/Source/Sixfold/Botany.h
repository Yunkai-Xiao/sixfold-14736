#pragma once
#include <algorithm>
#include <cmath>
namespace Conservatory {
constexpr double Circle=6.283185307179586;
struct Pt {
    double x=0,y=0;
    Pt operator+(Pt b)const{return {x+b.x,y+b.y};}
    Pt operator-(Pt b)const{return {x-b.x,y-b.y};}
    Pt operator*(double k)const{return {x*k,y*k};}
    double dot(Pt b)const{return x*b.x+y*b.y;}
    double norm()const{return dot(*this);}
};
inline Pt Unit(double degrees){
    double r=Circle*degrees/360;
    return {std::cos(r),std::sin(r)};
}
inline Pt Insect(int room,int id,double step){
    constexpr Pt spawn[]={{155,88},{127.5,135.63},{55,88},{124,46.43},{79,139}};
    constexpr Pt velocity[]={{-.57,.35},{.35,-.68},{-.18,.45},{.31,.75},{0,0}};
    constexpr int drift[]={0,5,11};
    return spawn[id]+velocity[id]*(step-35+drift[room]);
}
struct Aim {
    int room=0,x=10,y=88,phase=0,mark=30;
    double yaw=0;
    Pt Position(double t)const{return Pt{double(x),double(y)}+Unit(yaw)*(3*t);}
    double Spin(double t)const{return yaw+3*(t-30+phase);}
    void Move(int dx,int dy){x=std::clamp(x+dx,6,42);y=std::clamp(y+dy,55,121);}
    void Turn(int delta){phase=(phase+delta+30)%20-10;}
    void PointAt(Pt p){
        Pt v=p-Position(0);
        if(v.norm()>1)yaw=std::clamp(std::round(std::atan2(v.y,v.x)*360/Circle),-24.,24.);
    }
};
}
