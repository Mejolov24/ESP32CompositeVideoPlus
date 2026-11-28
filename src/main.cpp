#include <Arduino.h>
#include <CompositeVideo.h>
#include <CompositeGraphics.h>
#include <CompositeColor.h>
#include <AudioPWM.h>
#include <BufferHelper.h>
#include "esp_pm.h"

#include "font6x8.h"
Font<CompositeGraphics> font(6, 8, font6x8::pixels);
AudioPWM audio;

CompositeVideoBuffer scanout_buffer; // where we push
CompositeVideoBuffer frame_buffer; // where we render

VideoResolution_t resolution = VideoResolution_t::VIDEO_RES_NTSC_336x240P;
SubSampling_t subsampling = SubSampling_t::SUBSAMPLING_422; // recommended, saves memory and looks almost identical

CompositeGraphics graphics;
BufferHelper buffers;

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
    frame_buffer.init(resolution, subsampling, MemoryStorage_t::PREFER_INTERNAL);// create frame buffer, can be internal, but spi ram is better
    
    CompositeVideoBlitter::setup_video(scanout_buffer);
    graphics.set_buffer(frame_buffer);

    buffers.setup(scanout_buffer, frame_buffer, graphics);
    // if frame buffer is not needed, set the graphics buffer to the scanout buffer, and dont use the BufferHelper class.

}


void setup(){
    Serial.begin(115200);
    esp_pm_lock_handle_t powerManagementLock;
    esp_pm_lock_create(ESP_PM_CPU_FREQ_MAX, 0, "compositeCorePerformanceLock", &powerManagementLock);
    esp_pm_lock_acquire(powerManagementLock);

    setup_video();

    graphics.setFont(font);
    graphics.setTextColor(CompositeColor::fromRGB(255,255,255));
    
	
}

void loop()
{
    CompositeVideoBlitter::VBlank();

    graphics.clear(CompositeColor::fromRGB(0,0,255));
    buffers.AutoSP(); // swap buffers or copy them, based on memory
    graphics.clear(CompositeColor::fromRGB(255,0,0));
    buffers.AutoSP();
    
}