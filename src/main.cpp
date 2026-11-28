#include <Arduino.h>
#include <CompositeVideo.h>
#include <CompositeGraphics.h>
#include <CompositeColor.h>

#include "font6x8.h"
Font<CompositeGraphics> font(6, 8, font6x8::pixels);

CompositeVideoBuffer scanout_buffer; // where we push

VideoResolution_t resolution = VideoResolution_t::VIDEO_RES_NTSC_256x240P;
SubSampling_t subsampling = SubSampling_t::SUBSAMPLING_422; // recommended, saves memory and looks almost identical

CompositeGraphics graphics;

void resolution_set(VideoResolution_t res){
    
    scanout_buffer.deinit();
    scanout_buffer.init(res, subsampling,MemoryStorage_t::INTERNAL); //create scanout buffer, must be on internal or it will lag (depends on the RAM speed, but its recommended to keep it this way)
    CompositeVideoBlitter::setup_video(scanout_buffer);
    graphics.set_buffer(scanout_buffer);
}

void test() {
    for(uint16_t res = 0; res <= 2; res++){
    uint16_t xres = graphics.xres;
    uint16_t yres = graphics.yres;
        switch (res)
        {
        case 0:
            resolution_set(VideoResolution_t::VIDEO_RES_NTSC_256x240P);
            graphics.setCursor((xres / 2) - 32, (yres/2));
            graphics.print("NTSC_256x240P");
            break;
        case 1:
            resolution_set(VideoResolution_t::VIDEO_RES_NTSC_320x240P);
            graphics.setCursor((xres / 2) - 32, (yres/2));
            graphics.print("NTSC_320x240P");
            
            break;
        case 2:
            resolution_set(VideoResolution_t::VIDEO_RES_NTSC_336x240P);
            graphics.setCursor((xres / 2) - 32, (yres/2));
            graphics.print("NTSC_336x240P");
            break;
        
        default:
            break;
        }
        delay(5000);
        graphics.clear();
    }
}


void setup(){
    resolution_set(resolution);

    graphics.setFont(font);
    graphics.setTextColor(CompositeColor::fromRGB(255,255,255));
}

void loop()
{
    CompositeVideoBlitter::VBlank();
    test();
    
}