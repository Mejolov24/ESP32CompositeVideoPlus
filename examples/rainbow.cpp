#include <Arduino.h>
#include <CompositeVideo.h>
#include <CompositeGraphics.h>
#include <CompositeColor.h>

CompositeVideoBuffer scanout_buffer; // where we push
VideoResolution_t resolution = VideoResolution_t::VIDEO_RES_NTSC_336x240P;
SubSampling_t subsampling = SubSampling_t::SUBSAMPLING_422; // recommended, saves memory and looks almost identical

CompositeGraphics graphics;

void test_rainbow()
{
    uint16_t xres = graphics.xres;
    uint16_t yres = graphics.yres;

    for (uint16_t x = 0; x < xres; x++) {
        float angle = ((float)x / (float)xres) * 2.0f * M_PI;
        
        float base_u = cosf(angle);
        float base_v = sinf(angle);

        for (uint16_t y = 0; y < yres; y++) {
            float brightness_factor = 1.0f - ((float)y / (float)yres);
            brightness_factor = brightness_factor * brightness_factor;
            uint8_t luma = (uint8_t)(brightness_factor * 255.0f);
            float saturation = 127.0f * brightness_factor;
            uint8_t u = (uint8_t)(128.0f + saturation * base_u);
            uint8_t v = (uint8_t)(128.0f + saturation * base_v);

            graphics.dotFast(x, y, {luma, u, v});
        }
    }
}


void setup_video(){
    scanout_buffer.init(resolution, subsampling,MemoryStorage_t::INTERNAL); //create scanout buffer, must be on internal or it will lag (depends on the RAM speed, but its recommended to keep it this way)
    CompositeVideoBlitter::setup_video(scanout_buffer);
    graphics.set_buffer(scanout_buffer);
}


void setup(){

    setup_video();	
}

void loop()
{
    CompositeVideoBlitter::VBlank();
    test_rainbow();
    
}