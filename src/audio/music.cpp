#include "audio/world_profiles.h"
#include <cmath>
#include <algorithm>
namespace world_audio_detail {
    static float hz(int midi) { return 440.f*std::pow(2.f,(midi-69)/12.f); }
    static void note(Clip& c,int start,float duration,int pitch,int timbre,float gain) {
        int n=static_cast<int>(duration*MusicRate); float f=hz(pitch);
        for(int i=0;i<n;i++) {
            float t=i/float(MusicRate),u=i/float(n),p=Tau*f*t;
            float env=std::min(1.f,t/.035f)*std::min(1.f,(1-u)*8.f),v=0;
            switch(timbre) {
                case 0:v=std::sin(p)+.13f*std::sin(2*p);break;
                case 1:v=(std::sin(p)+.25f*std::sin(4*p))*std::exp(-5*u);break;
                case 2:v=(std::sin(p)+.28f*std::sin(2*p)+.12f*std::sin(3*p))*std::exp(-3*u);break;
                case 3:v=(std::sin(p)+.35f*std::sin(p*1.003f))*std::sin(3.14159265f*u);break;
                case 4:v=(std::sin(p)+.24f*std::sin(2.76f*p))*std::exp(-4*u);break;
                default:v=(std::sin(p)+.2f*std::sin(2*p)+.08f*std::sin(4*p))*std::exp(-2*u);break;
            }
            c[(start+i)%c.size()]+=gain*v*env;
        }
    }
    Clip score(const Profile& p,int id) {
        float beat=60.f/p.tempo;
        size_t n=static_cast<size_t>(32*beat*MusicRate);
        Clip harmony(n,0), melody(n,0), detail(n,0);
        const int roots[3][8]={{0,5,9,7,0,4,5,7},{0,9,5,7,4,9,5,7},{0,5,0,7,9,4,5,7}};
        const int motif[]={0,4,7,9,7,4,2,7,4,9,12,7,2,4,7,2};
        const int* progression=roots[id%3];
        for(int bar=0;bar<8;bar++) {
            int r=progression[bar],third=r==9||r==4?3:4;
            int chord[]={0,third,7};
            for(int interval:chord) note(harmony,int(bar*4*beat*MusicRate),3.9f*beat,p.root+r+interval-12,3,.065f);
            for(int j=0;j<4;j++) {
                int m=chord[(bar+j+id)%3];
                if(j%2==1) m=motif[(bar*2+j+id)%16];
                if((j+bar+id)%5!=0)
                    note(melody,int((bar*4+j)*beat*MusicRate),beat*.88f,p.root+r+m,p.timbre,.16f);
                if(j%2==0)
                    note(detail,int((bar*4+j+.5f)*beat*MusicRate),beat*.65f,p.root+r+chord[(j+bar)%3]+12,(p.timbre+2)%6,.075f);
            }
        }
        Clip c; c.reserve(n*3);
        for(const auto* stem:{&harmony,&melody,&detail}) c.insert(c.end(),stem->begin(),stem->end());
        return c;
    }
}
