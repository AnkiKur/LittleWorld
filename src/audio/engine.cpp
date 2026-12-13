#include "audio/engine.h"
#include "audio/sounds.h"
#include <algorithm>
#include <cmath>

float AudioEngine::coefficient(float hz) { return 1.f-std::exp(-6.2831853f*hz/Rate); }

float AudioEngine::bedSample(Bed& b) {
        if(!b.clip || b.clip->empty()) return 0;
        float v=(*b.clip)[b.pos];
        b.pos=(b.pos+1)%b.clip->size();
        return v*b.gain;
    }

float AudioEngine::musicSample(Bed& b) {
        const auto& c=*b.clip;
        std::size_t n=c.size()/3;
        if(!n) return 0;
        std::size_t a=static_cast<std::size_t>(b.phase), z=(a+1)%n;
        float u=static_cast<float>(b.phase-a), v=0;
        for(std::size_t j=0;j<3;j++)
            v+=arrangement[j]*(c[j*n+a]+u*(c[j*n+z]-c[j*n+a]));
        b.phase+=tempo;
        if(b.phase>=n) b.phase-=n;
        return v*b.gain;
    }

void AudioEngine::render() {
        constexpr float fadeStep=1.f/(Rate*2.5f);
        constexpr float gainStep=1.f/(Rate*.15f);
        for(int i=0;i<Frames;i++) {
            float left=0,right=0;
            tempo+=(tempoTarget-tempo)*.00008f;
            for(int j=0;j<3;j++) arrangement[j]+=(arrangementTarget[j]-arrangement[j])*.00008f;
            for(int j=0;j<LayerCount;j++)
                gains[j]+=std::clamp(targets[j]-gains[j],-gainStep,gainStep);
            for(int j=0;j<3;j++) {
                auto& t=beds[j];
                float v=0;
                for(auto& bed:t.slots) if(bed.clip) {
                    float target=bed.clip==t.selected?1.f:0.f;
                    bed.gain+=std::clamp(target-bed.gain,-fadeStep,fadeStep);
                    v+=j==Music?musicSample(bed):bedSample(bed);
                    if(target==0 && bed.gain<=0) bed={};
                }
                cutoff[j]+=(cutoffTarget[j]-cutoff[j])*.00015f;
                filtered[j]+=cutoff[j]*(v-filtered[j]);
                v=filtered[j]*gains[j];
                left+=v; right+=v;
            }
            for(auto& v:voices) if(v.clip) {
                std::size_t a=static_cast<std::size_t>(v.pos), b=std::min(a+1,v.clip->size()-1);
                float u=static_cast<float>(v.pos-a);
                float sample=(*v.clip)[a]+u*((*v.clip)[b]-(*v.clip)[a]);
                v.pos+=v.rate;
                v.state+=v.filter*(sample-v.state);
                float x=v.state*gains[Objects];
                left+=x*v.left; right+=x*v.right;
                if(v.pos>=v.clip->size()) v={};
            }
            // Short stereo feedback delays, with bounded feedback and smooth wet mix.
            wet+=(wetTarget-wet)*.00015f;
            feedback+=(feedbackTarget-feedback)*.00015f;
            float echoL=delayL[delayIndexL],echoR=delayR[delayIndexR];
            delayL[delayIndexL]=left+echoR*feedback;
            delayR[delayIndexR]=right+echoL*feedback;
            delayIndexL=(delayIndexL+1)%DelayL;
            delayIndexR=(delayIndexR+1)%DelayR;
            left+=wet*echoL; right+=wet*echoR;
            float peak=std::max(std::abs(left),std::abs(right));
            float desired=peak>.85f?.85f/peak:1.f;
            limiter=std::min(desired,limiter+(1.f-limiter)*.0002f);
            buffer[2*i]=left*limiter; buffer[2*i+1]=right*limiter;
        }
    }

bool AudioEngine::start(const std::function<void()>& progress) {
        if(ready) return true;
        if(!IsAudioDeviceReady()) return false;
        for(int k=0;k<OBJECT_COUNT;k++) {
            for(int variant=0;variant<2;variant++) {
                clips[k][variant]=objectClip(k,Rate,false,variant);
                if(soundProfiles[k].repeat>0) calls[k][variant]=objectClip(k,Rate,true,variant);
            }
            if(progress) progress();
        }
        SetAudioStreamBufferSizeDefault(Frames);
        stream=LoadAudioStream(Rate,32,2);
        if(!stream.buffer) return false;
        ready=true;
        PlayAudioStream(stream);
        update();
        return true;
    }

int AudioEngine::activeVoices() const {
        return static_cast<int>(std::count_if(voices.begin(),voices.end(),[](const Voice& v){return v.clip!=nullptr;}));
    }

int AudioEngine::activeBeds() const {
        int n=0; for(const auto& t:beds) for(const auto& b:t.slots) if(b.clip) ++n;
        return n;
    }

std::size_t AudioEngine::pcmBytes() const {
        std::size_t n=0; for(const auto& bank:clips) for(const auto& c:bank) n+=c.capacity()*sizeof(float);
        for(const auto& bank:calls) for(const auto& c:bank) n+=c.capacity()*sizeof(float);
        return n;
    }

void AudioEngine::blockStats(double now,double& mean,double& peak,int& count) const {
        mean=peak=0; count=0;
        for(const auto& b:blockTimings) if(b.time>0 && now-b.time<=4.0) {
            mean+=b.ms; peak=std::max(peak,b.ms); ++count;
        }
        if(count) mean/=count;
    }

bool AudioEngine::available() const { return ready; }

void AudioEngine::setGain(Layer layer,float gain) { targets[layer]=std::clamp(gain,0.f,1.f); }

void AudioEngine::setBed(Layer layer,const Clip* clip) {
        if(layer>=Objects) return;
        auto& t=beds[layer];
        if(t.selected==clip) return;
        if(clip && !clip->empty()) {
            auto existing=std::find_if(t.slots.begin(),t.slots.end(),[&](const Bed& b){return b.clip==clip;});
            if(existing==t.slots.end()) {
                auto free=std::find_if(t.slots.begin(),t.slots.end(),[](const Bed& b){return !b.clip;});
                if(free==t.slots.end()) return; // Capacity covers all 13 world themes.
                *free={clip,0,0};
            }
        } else clip=nullptr;
        t.selected=clip;
    }

void AudioEngine::setArrangement(float speed,float harmony,float melody,float detail) {
        tempoTarget=.5f*std::clamp(speed,.6f,1.1f);
        arrangementTarget={harmony,melody,detail};
    }

void AudioEngine::setAcoustics(float musicHz,float ambienceHz,float weatherHz,float amount,float decay) {
        cutoffTarget={coefficient(musicHz),coefficient(ambienceHz),coefficient(weatherHz)};
        wetTarget=std::clamp(amount,0.f,.25f);
        feedbackTarget=std::clamp(decay,0.f,.65f);
    }

void AudioEngine::play(int k,float x,float depth,float speed,bool periodic) {
        if(!ready || k<0 || k>=OBJECT_COUNT) return;
        const unsigned variant=(variation++ ^ static_cast<unsigned>(k))&1u;
        const auto& clip=periodic?calls[k][variant]:clips[k][variant];
        if(clip.empty()) return;
        if(periodic && std::count_if(voices.begin(),voices.end(),[](const Voice& v){return v.clip!=nullptr;})>=6) return;
        auto it=std::find_if(voices.begin(),voices.end(),[](const Voice& v){return !v.clip;});
        if(it==voices.end()) return;
        float pan=std::clamp(x,0.f,1.f);
        depth=std::clamp(depth,0.f,1.f);
        float gain=.48f+.52f*depth;
        float rate=soundProfiles[k].family==SoundFamily::Motor?std::clamp(speed,.75f,1.25f):1.f;
        *it={&clip,0,gain*std::sqrt(1.f-pan),gain*std::sqrt(pan),rate,
             coefficient(2500.f+15500.f*depth),0};
    }

void AudioEngine::update() {
        blocksLastUpdate=0;
        if(!ready) return;
        // Raylib uses two sub-buffers. Bound work even after a stalled frame.
        for(int i=0;i<2 && IsAudioStreamProcessed(stream);i++) {
            const double begin=GetTime();
            render(); UpdateAudioStream(stream,buffer.data(),Frames); ++blocksLastUpdate;
            const double end=GetTime();
            blockTimings[blockCursor]={end,(end-begin)*1000.0};
            blockCursor=(blockCursor+1)%blockTimings.size();
        }
    }

void AudioEngine::stop() {
        if(!ready) return;
        StopAudioStream(stream); UnloadAudioStream(stream);
        ready=false; voices={}; beds={};
        delayL={}; delayR={}; filtered={}; delayIndexL=delayIndexR=0;
        wet=wetTarget=0; feedback=feedbackTarget=.25f; limiter=1;
        cutoff=cutoffTarget={1,1,1};
        tempo=tempoTarget=.5f; arrangement=arrangementTarget={1,1,1};
    }
