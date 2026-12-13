#include "audio/world_profiles.h"
#include <cmath>
namespace world_audio_detail {
static void seam(Clip& c);
    static float noise(unsigned& s) { s=1664525u*s+1013904223u; return float(s>>8)/8388608.f-1.f; }
    Clip nature(const Profile& p,int id) {
        Clip c(Rate*8); unsigned seed=12345u+unsigned(id)*7919u; float low=0,mid=0;
        for(size_t i=0;i<c.size();i++) {
            float t=i/float(Rate),n=noise(seed); low+=.008f*(n-low); mid+=.09f*(n-mid);
            float wave=.55f+.45f*std::sin(Tau*t/4.f);
            float bird=0,phase=std::fmod(t+id*.37f,2.f);
            if(phase<.19f) bird=std::sin(Tau*(1150*phase+2200*phase*phase))*std::sin(3.14159265f*phase/.19f);
            if(id==7 && phase<.19f) bird=std::sin(Tau*170*phase)*std::sin(3.14159265f*phase/.19f);
            float hum=std::sin(Tau*55*t)*(.5f+.5f*std::sin(Tau*t/8.f));
            c[i]=p.wind*low*1.8f+p.water*mid*wave*.8f+p.birds*bird*.13f+p.hum*hum*.13f;
        }
        seam(c); return c;
    }
    static void seam(Clip& c) {
        // Fade both ends of noise loops to zero; avoids discontinuities at wrap.
        for(int i=0;i<Rate/50;i++) {float g=i/float(Rate/50);c[i]*=g;c[c.size()-1-i]*=g;}
    }
    Clip weatherLoop(int w) {
        Clip c(Rate*8); unsigned seed=98765u+unsigned(w); float low=0,mid=0;
        for(size_t i=0;i<c.size();i++) {
            float n=noise(seed),t=i/float(Rate);low+=.005f*(n-low);mid+=.15f*(n-mid);
            switch(w) {
                case 1:c[i]=low*1.4f;break;
                case 2:c[i]=.25f*n+.65f*mid;break;
                case 3:c[i]=low*.8f*(.6f+.4f*std::sin(Tau*t/4));break;
                case 4:c[i]=low*.45f;break;
            }
        }
        seam(c);return c;
    }
}
