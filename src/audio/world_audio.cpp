#include "audio/world_audio.h"
#include "audio/world_profiles.h"
#include "audio/sounds.h"
#include "render/scene.h"
#include <algorithm>
using namespace world_audio_detail;

    void WorldAudio::start(const std::function<void()>& progress) {
        for(int i=0;i<13;i++) {scores[i]=score(profiles[i],i);if(i!=12) surroundings[i]=nature(profiles[i],i); if(progress) progress();}
        for(int i=1;i<5;i++) { weather[i]=weatherLoop(i); if(progress) progress(); }
    }
    size_t WorldAudio::pcmBytes() const {
        size_t n=0; for(const auto& c:scores) n+=c.capacity()*sizeof(float);
        for(const auto& c:surroundings) n+=c.capacity()*sizeof(float);
        for(const auto& c:weather) n+=c.capacity()*sizeof(float);
        return n;
    }
    void WorldAudio::update(AudioEngine& mixer,const Landscape& l) {
        int id=static_cast<int>(l.type),w=static_cast<int>(l.weather);
        bool valid=id>=0 && id<13, air=valid && id!=12;
        mixer.setBed(AudioEngine::Music,valid?&scores[id]:nullptr);
        mixer.setBed(AudioEngine::Ambience,air?&surroundings[id]:nullptr);
        mixer.setBed(AudioEngine::WeatherLayer,air&&w>0&&w<5?&weather[w]:nullptr);
        const float dayGain[]={.85f,1.f,.72f,.42f};
        const float seasonGain[]={1.f,1.f,.85f,.72f};
        float d=air?dayGain[static_cast<int>(l.daytime)]:1.f;
        float s=air?seasonGain[static_cast<int>(l.season)]:1.f;
        const int day=air?static_cast<int>(l.daytime):1;
        const int season=air?static_cast<int>(l.season):1;
        const float speeds[]={.90f,1.f,.80f,.60f};
        const float melodies[]={.85f,1.f,.65f,.24f};
        const float details[]={.55f,1.f,.35f,.08f};
        const float seasonalDetail[]={.85f,1.f,.55f,.30f};
        mixer.setArrangement(speeds[day],1.f,melodies[day],details[day]*seasonalDetail[season]);
        mixer.setGain(AudioEngine::Music,.22f*d*s*(w==2?.72f:w==4?.8f:1.f));
        mixer.setGain(AudioEngine::Ambience,.18f*(.45f+.55f*d)*s);
        mixer.setGain(AudioEngine::WeatherLayer,w==2?.24f:.12f);
        // Artistic weather coloration, not a physical atmospheric simulation.
        const float musicHz[]={18000,9500,4200,3000,2400};
        const float ambienceHz[]={18000,12000,6500,3800,2800};
        const float weatherHz[]={18000,14000,12000,6500,5000};
        const float roomWet[]={.09f,.025f,.035f,.19f,.08f,.055f,.14f,.045f,.025f,.04f,.025f,.11f,0};
        const float roomDecay[]={.32f,.18f,.22f,.58f,.30f,.24f,.45f,.24f,.18f,.22f,.18f,.38f,0};
        mixer.setAcoustics(air?musicHz[w]:18000.f,air?ambienceHz[w]:18000.f,
            air?weatherHz[w]:18000.f,air?roomWet[id]:0.f,air?roomDecay[id]:0.f);
    }

// Match acoustic distance to the same depth mapping used by rendering.
float acousticDepth(const Landscape& l,int k,float y) {
    if(l.type==LandscapeType::Empty || l.type==LandscapeType::Space) return 1.f;
    auto zone=catalog[k].zone;
    float scale=perspective(l,zone,y);
    return std::clamp(zone==SZ::Air?(scale-.85f)/.25f:(scale-.72f)/.55f,0.f,1.f);
}
float callInterval(int k,const Landscape& l) {
    float base=soundProfiles[k].repeat;
    if(l.type==LandscapeType::Empty || l.type==LandscapeType::Space) return base;
    bool night=l.daytime==Daytime::Night;
    if(k==28 || k==30 || k==24) return base*(night?.60f:1.35f);
    if(catalog[k].category==OC::Insect || soundProfiles[k].family==SoundFamily::Bird)
        return base*(night?2.8f:l.daytime==Daytime::Morning?.75f:1.f);
    return base;
}
