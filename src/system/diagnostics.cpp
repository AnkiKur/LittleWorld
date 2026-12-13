#include "system/diagnostics.h"
#include "audio/engine.h"
#include "audio/world_audio.h"
#include "objects/catalog.h"
#include "raylib.h"
#include <algorithm>
#include <cstdio>

void Diagnostics::record(float ms) {
        frames[cursor]=ms; cursor=(cursor+1)%frames.size();
        count=std::min(count+1,frames.size());
    }
void Diagnostics::draw(int w,int h,const Landscape& l,size_t objectCount,const AudioEngine& mixer,const WorldAudio& world) const {
        if(!visible || w<320 || h<300) return;
        const char* names[]={"Forest","Meadow","Coast","Mountains","Winter forest","Village","City","Swamp","Wheat field","River","Desert","Jungle","Space"};
        const char* seasons[]={"Spring","Summer","Autumn","Winter"};
        const char* days[]={"Morning","Day","Evening","Night"};
        const char* weather[]={"Clear","Cloudy","Rain","Snow","Fog"};
        int font=std::clamp(h/48,12,22), line=font+5;
        int width=std::min(w-16,540), x=8,y=8;
        int graph=std::min(65,h/10);
        int height=15*line+graph+16;
        while(height>h-16 && font>10) { --font; line=font+5; height=15*line+graph+16; }
        if(height>h-16) return;
        DrawRectangle(x,y,width,height,Fade(BLACK,.90f));
        BeginScissorMode(x,y,width,height);
        x+=10; y+=8;
        char buf[192];
        auto text=[&](const char* v,Color c=RAYWHITE){DrawText(v,x,y,font,c); y+=line;};
        text("LITTLEWORLD / DIAGNOSTICS [Hold F2: 5s]",SKYBLUE);
        text(unlimited?"F3: Uncapped (VSync off requested)":"F3: 60 FPS (software limit)",SKYBLUE);
        float sum=0,peak=0; for(size_t i=0;i<count;i++){sum+=frames[i]; peak=std::max(peak,frames[i]);}
        float avg=count?sum/count:0;
        std::snprintf(buf,sizeof(buf),"FPS %.1f | frame %.2f ms | max %.2f",avg>0?1000.f/avg:0,avg,peak); text(buf);
        int gx=x,gy=y,gw=width-20;
        DrawRectangle(gx,gy,gw,graph,Fade(GRAY,.25f));
        float ceiling=std::max(33.34f,peak);
        int target=gy+graph-int(graph*16.667f/ceiling);
        DrawLine(gx,target,gx+gw,target,GRAY);
        for(size_t i=1;i<count;i++) {
            size_t a=(cursor+frames.size()-count+i-1)%frames.size(),b=(a+1)%frames.size();
            DrawLine(gx+int((i-1)*gw/(frames.size()-1)),gy+graph-int(graph*frames[a]/ceiling),
                     gx+int(i*gw/(frames.size()-1)),gy+graph-int(graph*frames[b]/ceiling),GREEN);
        }
        y+=graph+4;
        std::snprintf(buf,sizeof(buf),"Objects: %zu / 100",objectCount); text(buf);
        std::snprintf(buf,sizeof(buf),"Audio: %s | voices %d / %d",mixer.available()?"ON":"OFF",mixer.activeVoices(),AudioEngine::MaxVoices); text(buf);
        std::snprintf(buf,sizeof(buf),"Beds: %d | blocks/frame: %d",mixer.activeBeds(),mixer.blocksLastUpdate); text(buf);
        std::snprintf(buf,sizeof(buf),"Audio CPU/frame: %.3f ms",audio*1000); text(buf);
        double blockMean,blockPeak; int blockCount;
        mixer.blockStats(GetTime(),blockMean,blockPeak,blockCount);
        if(blockCount) std::snprintf(buf,sizeof(buf),"Block avg/max: %.3f / %.3f ms (%d)",blockMean,blockPeak,blockCount);
        else std::snprintf(buf,sizeof(buf),"Block avg/max: n/a (4s)");
        text(buf);
        std::snprintf(buf,sizeof(buf),"Background CPU: %.3f ms",background*1000); text(buf);
        std::snprintf(buf,sizeof(buf),"Objects CPU: %.3f ms",objects*1000); text(buf);
        std::snprintf(buf,sizeof(buf),"PCM allocation: %.1f MiB",(mixer.pcmBytes()+world.pcmBytes())/1048576.0); text(buf);
        std::snprintf(buf,sizeof(buf),"Audio startup: %.2f s | %dx%d",startup,w,h); text(buf);
        int id=static_cast<int>(l.type);
        std::snprintf(buf,sizeof(buf),"Landscape: %s",id>=0&&id<LANDSCAPE_COUNT?names[id]:"Empty"); text(buf);
        std::snprintf(buf,sizeof(buf),"%s / %s / %s",seasons[int(l.season)],days[int(l.daytime)],weather[int(l.weather)]); text(buf);
        auto seconds=static_cast<unsigned long long>(std::max(0.0,GetTime()-started));
        std::snprintf(buf,sizeof(buf),"Session: %02llu:%02llu:%02llu",seconds/3600,seconds/60%60,seconds%60); text(buf);
        EndScissorMode();
    }
