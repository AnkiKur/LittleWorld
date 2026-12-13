#include "audio/sounds.h"
#include <algorithm>
#include <cmath>

const SoundProfile soundProfiles[]={
    {SoundFamily::Growl, 95.f, 0.650f, 9.f, 7.f}, // Bear
    {SoundFamily::Call, 690.f, 0.230f, 18.f, 0.f}, // Rabbit
    {SoundFamily::Call, 510.f, 0.650f, 4.f, 6.f}, // Cat
    {SoundFamily::Growl, 180.f, 0.420f, 13.f, 5.f}, // Dog
    {SoundFamily::Call, 125.f, 0.850f, 6.f, 9.f}, // Elephant
    {SoundFamily::Call, 150.f, 0.480f, 15.f, 6.f}, // Pig
    {SoundFamily::Call, 105.f, 0.900f, 3.f, 8.f}, // Cow
    {SoundFamily::Bird, 310.f, 0.450f, 9.f, 5.f}, // Duck
    {SoundFamily::Water, 430.f, 0.350f, 8.f, 0.f}, // Fish
    {SoundFamily::Chime, 738.f, 0.420f, 4.f, 0.f}, // Butterfly
    {SoundFamily::Chime, 354.f, 0.240f, 5.f, 0.f}, // Apple
    {SoundFamily::Chime, 522.f, 0.285f, 6.f, 0.f}, // Orange
    {SoundFamily::Chime, 690.f, 0.330f, 7.f, 0.f}, // Banana
    {SoundFamily::Chime, 858.f, 0.375f, 8.f, 0.f}, // Pear
    {SoundFamily::Chime, 474.f, 0.420f, 2.f, 0.f}, // Grapes
    {SoundFamily::Chime, 642.f, 0.240f, 3.f, 0.f}, // Carrot
    {SoundFamily::Chime, 810.f, 0.285f, 4.f, 0.f}, // Tomato
    {SoundFamily::Chime, 426.f, 0.330f, 5.f, 0.f}, // Broccoli
    {SoundFamily::Chime, 594.f, 0.375f, 6.f, 0.f}, // Pumpkin
    {SoundFamily::Chime, 762.f, 0.420f, 7.f, 0.f}, // Eggplant
    {SoundFamily::Motor, 115.f, 0.500f, 9.f, 5.f}, // Car
    {SoundFamily::Space, 740.f, 0.450f, 8.f, 8.f}, // Satellite
    {SoundFamily::Call, 125.f, 0.700f, 9.f, 8.f}, // Camel
    {SoundFamily::Motor, 58.f, 1.100f, 10.f, 0.f}, // Rocket
    {SoundFamily::Bird, 110.f, 0.550f, 14.f, 5.f}, // Frog
    {SoundFamily::Motor, 65.f, 0.650f, 14.f, 6.f}, // Tractor
    {SoundFamily::Growl, 390.f, 0.400f, 18.f, 8.f}, // Fox
    {SoundFamily::Bird, 1050.f, 0.300f, 16.f, 6.f}, // Squirrel
    {SoundFamily::Bird, 290.f, 0.850f, 3.f, 8.f}, // Owl
    {SoundFamily::Call, 340.f, 0.250f, 17.f, 0.f}, // Hedgehog
    {SoundFamily::Growl, 240.f, 0.950f, 3.f, 9.f}, // Wolf
    {SoundFamily::Call, 330.f, 0.550f, 6.f, 8.f}, // Deer
    {SoundFamily::Call, 135.f, 0.800f, 4.f, 9.f}, // Moose
    {SoundFamily::Call, 260.f, 0.600f, 12.f, 6.f}, // Goat
    {SoundFamily::Bird, 1350.f, 0.350f, 9.f, 7.f}, // Marmot
    {SoundFamily::Bird, 920.f, 0.600f, 5.f, 8.f}, // Eagle
    {SoundFamily::Bird, 480.f, 0.500f, 13.f, 5.f}, // Chicken
    {SoundFamily::Bird, 520.f, 0.950f, 5.f, 9.f}, // Rooster
    {SoundFamily::Call, 210.f, 0.650f, 10.f, 7.f}, // Sheep
    {SoundFamily::Call, 310.f, 0.850f, 8.f, 8.f}, // Horse
    {SoundFamily::Bird, 2200.f, 0.200f, 18.f, 6.f}, // Mouse
    {SoundFamily::Bird, 1700.f, 0.350f, 17.f, 4.f}, // Sparrow
    {SoundFamily::Bird, 280.f, 0.650f, 5.f, 6.f}, // Pigeon
    {SoundFamily::Bird, 720.f, 0.650f, 7.f, 7.f}, // Gull
    {SoundFamily::Bird, 430.f, 0.500f, 10.f, 8.f}, // Heron
    {SoundFamily::Bird, 390.f, 0.500f, 6.f, 8.f}, // Swan
    {SoundFamily::Call, 290.f, 0.300f, 13.f, 0.f}, // Beaver
    {SoundFamily::Noise, 850.f, 0.220f, 18.f, 0.f}, // Crab
    {SoundFamily::Water, 240.f, 0.450f, 5.f, 0.f}, // Octopus
    {SoundFamily::Water, 620.f, 0.500f, 3.f, 0.f}, // Jellyfish
    {SoundFamily::Water, 780.f, 0.320f, 9.f, 0.f}, // Seahorse
    {SoundFamily::Bird, 1900.f, 0.550f, 7.f, 6.f}, // Dolphin
    {SoundFamily::Noise, 420.f, 0.250f, 6.f, 0.f}, // Turtle
    {SoundFamily::Noise, 250.f, 0.300f, 4.f, 0.f}, // Snail
    {SoundFamily::Buzz, 180.f, 0.550f, 7.f, 4.f}, // Bee
    {SoundFamily::Chime, 738.f, 0.240f, 8.f, 0.f}, // Ladybug
    {SoundFamily::Buzz, 2600.f, 0.400f, 19.f, 5.f}, // Grasshopper
    {SoundFamily::Buzz, 95.f, 0.400f, 12.f, 6.f}, // Dragonfly
    {SoundFamily::Noise, 700.f, 0.200f, 19.f, 0.f}, // Scorpion
    {SoundFamily::Noise, 900.f, 0.200f, 12.f, 0.f}, // Lizard
    {SoundFamily::Noise, 1400.f, 0.600f, 5.f, 7.f}, // Snake
    {SoundFamily::Call, 430.f, 0.600f, 14.f, 5.f}, // Monkey
    {SoundFamily::Growl, 85.f, 0.800f, 12.f, 8.f}, // Tiger
    {SoundFamily::Bird, 1100.f, 0.550f, 12.f, 5.f}, // Parrot
    {SoundFamily::Bird, 650.f, 0.550f, 8.f, 6.f}, // Toucan
    {SoundFamily::Motor, 85.f, 0.700f, 7.f, 6.f}, // Bus
    {SoundFamily::Bell, 650.f, 0.500f, 5.f, 6.f}, // Tram
    {SoundFamily::Bell, 1050.f, 0.350f, 8.f, 6.f}, // Bicycle
    {SoundFamily::Motor, 150.f, 0.600f, 16.f, 5.f}, // Motorcycle
    {SoundFamily::Motor, 52.f, 0.700f, 18.f, 7.f}, // Combine
    {SoundFamily::Motor, 45.f, 0.800f, 22.f, 5.f}, // Helicopter
    {SoundFamily::Motor, 90.f, 0.850f, 5.f, 7.f}, // Airplane
    {SoundFamily::Bell, 95.f, 0.900f, 2.f, 9.f}, // Ship
    {SoundFamily::Water, 290.f, 0.600f, 4.f, 7.f}, // Sailboat
    {SoundFamily::Water, 190.f, 0.550f, 5.f, 6.f}, // Rowboat
    {SoundFamily::Space, 420.f, 0.700f, 4.f, 9.f}, // SpaceStation
    {SoundFamily::Space, 180.f, 0.450f, 3.f, 0.f}, // Asteroid
    {SoundFamily::Space, 880.f, 0.650f, 4.f, 0.f}, // Comet
    {SoundFamily::Space, 560.f, 0.400f, 11.f, 8.f}, // Astronaut
    {SoundFamily::Chime, 354.f, 0.420f, 4.f, 0.f}, // Snowman
    {SoundFamily::Noise, 650.f, 0.500f, 8.f, 6.f}, // Sled
    {SoundFamily::Chime, 690.f, 0.285f, 6.f, 0.f}, // Mushroom
    {SoundFamily::Chime, 858.f, 0.330f, 7.f, 0.f}, // Flower
    {SoundFamily::Chime, 474.f, 0.375f, 8.f, 0.f}, // Wheat
    {SoundFamily::Chime, 642.f, 0.420f, 2.f, 0.f}, // Strawberry
    {SoundFamily::Chime, 810.f, 0.240f, 3.f, 0.f}, // Watermelon
    {SoundFamily::Chime, 426.f, 0.285f, 4.f, 0.f}, // Pineapple
    {SoundFamily::Chime, 594.f, 0.330f, 5.f, 0.f}, // Cucumber
    {SoundFamily::Chime, 762.f, 0.375f, 6.f, 0.f}, // Corn
    {SoundFamily::Chime, 378.f, 0.420f, 7.f, 0.f}, // Radish
};
static_assert(sizeof(soundProfiles)/sizeof(soundProfiles[0])==OBJECT_COUNT);
std::vector<float> objectClip(int k,int rate,bool periodic,int variant) {
    const auto& p=soundProfiles[k];
    const float duration=p.duration*(periodic?.85f:1.f)*(variant?1.08f:.96f);
    std::vector<float> pcm(static_cast<std::size_t>(rate*duration));
    constexpr float tau=6.283185307f;
    unsigned rng=1234567u+static_cast<unsigned>(k)*7919u+(periodic?17u:0u)+static_cast<unsigned>(variant)*104729u;
    float phase=0, low=0;
    for(std::size_t i=0;i<pcm.size();++i) {
        float t=static_cast<float>(i)/rate,u=static_cast<float>(i)/pcm.size();
        rng=rng*1664525u+1013904223u;
        float noise=static_cast<float>(rng>>8)/8388608.f-1.f;
        low+=.08f*(noise-low);
        float wobble=std::sin(tau*p.modulation*t);
        float sweep=1.f;
        if(p.family==SoundFamily::Bird || p.family==SoundFamily::Water) sweep=.8f+.5f*u+.18f*wobble;
        if(p.family==SoundFamily::Call || p.family==SoundFamily::Growl) sweep=1.15f-.4f*u+.08f*wobble;
        if(p.family==SoundFamily::Motor) sweep=.75f+.45f*u;
        // Distinct call contours, rather than a single oscillator sweep for every animal.
        float pulse=1.f;
        auto syllable=[&](float start,float length) {
            float q=(u-start)/length;
            return q>0 && q<1 ? std::sin(3.14159265f*q) : 0.f;
        };
        switch(k) {
            case 2: sweep=.85f+.55f*std::sin(3.14159265f*u); break; // meow
            case 3: pulse=syllable(0,.43f)+syllable(.52f,.45f); sweep=1.3f-.55f*u; break;
            case 6: sweep=.92f+.12f*std::sin(tau*u); break;
            case 7: case 24: pulse=syllable(0,.42f)+syllable(.50f,.48f); break;
            case 28: pulse=syllable(0,.38f)+syllable(.48f,.50f); sweep=.96f-.12f*u; break;
            case 30: sweep=.75f+.65f*std::sin(3.14159265f*u); break;
            case 37: pulse=syllable(0,.20f)+syllable(.23f,.23f)+syllable(.49f,.50f); break;
            case 39: sweep=1.45f-.85f*u+.12f*wobble; break;
            case 41: case 63: pulse=.25f+.75f*std::abs(std::sin(tau*2.5f*u)); break;
            default: break;
        }
        phase+=tau*p.hz*sweep*(variant?1.045f:.975f)/rate;
        float a=std::sin(phase), b=std::sin(2*phase), c=std::sin(3*phase), v=0;
        switch(p.family) {
            case SoundFamily::Growl: v=(.55f*a+.22f*b+.12f*c+.25f*low)*(.65f+.35f*wobble); break;
            case SoundFamily::Call: v=(.65f*a+.24f*b+.11f*c)*(.75f+.25f*wobble); break;
            case SoundFamily::Bird: v=(.8f*a+.2f*b)*(.5f+.5f*wobble); break;
            case SoundFamily::Buzz: v=(.55f*a+.25f*b+.15f*c)*(.65f+.35f*wobble); break;
            case SoundFamily::Noise: v=(noise-low)*(.45f+.35f*wobble); break;
            case SoundFamily::Water: v=(.65f*a+.2f*low)*(.5f+.5f*wobble); break;
            case SoundFamily::Motor: v=(.45f*a+.25f*b+.15f*c+.3f*low)*(.7f+.3f*wobble); break;
            case SoundFamily::Bell: v=(.65f*a+.25f*std::sin(phase*2.41f))*std::exp(-3.f*u); break;
            case SoundFamily::Space: v=.65f*std::sin(phase+1.4f*wobble)+.2f*std::sin(phase*1.5f); break;
            case SoundFamily::Chime: v=(.65f*a+.25f*std::sin(phase*1.5f))*std::exp(-3.f*u); break;
        }
        float env=std::min(1.f,t/.018f)*std::min(1.f,(duration-t)/.065f);
        pcm[i]=v*env*pulse*(periodic?.13f:.30f);
    }
    return pcm;
}
