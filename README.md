# ESP32CompositeVideoPlus
ESP32 EIA RS-170A Analog video library.

![Thumbnail](https://github.com/Mejolov24/ESP32CompositeVideoPlus/blob/master/thumbnail.png?raw=true)

This repository is a fork of Marciot's [ESP32CompositeVideoColor](https://github.com/marciot/ESP32CompositeColorVideo) that adds YUV color scheme, chroma subsampling and more color range.

## Features
 - Subsampling modes
    - 4:4:4 (Full color)
    - 4:2:2 (Half horizontal color, appears nearly the same to the human eye)
    - 4:0:0 (No color)
 - Audio support via PWM (Low pass filter recommended)

### TODO:
 - [ ] PAL Support
 - [ ] Change color mode to RGB565
 - [ ] VBlank boolean
 - [ ] Stop video method
 - [ ] Stop audio method

# Documentation
## Minimal example

```cpp
#include <Arduino.h>
#include <CompositeVideo.h>
#include <CompositeGraphics.h>
#include <CompositeColor.h>

CompositeVideoBuffer scanout_buffer;
VideoResolution_t resolution = VideoResolution_t::VIDEO_RES_NTSC_336x240P;
SubSampling_t subsampling = SubSampling_t::SUBSAMPLING_422; // recommended, saves memory and looks almost identical

CompositeGraphics graphics

void setup_video(){
    scanout_buffer.init(resolution, subsampling,MemoryStorage_t::INTERNAL); //create scanout buffer, must be on internal or it will lag (depends on the RAM speed, but its recommended to keep it this way)
    CompositeVideoBlitter::setup_video(scanout_buffer);
    graphics.set_buffer(scanout_buffer);
    graphics.clear(CompositeColor::fromRGB(0,0,255)); // Set blue color
}

void setup(){
    setup_video();	
}

void loop()
{
    CompositeVideoBlitter::VBlank();
}
```

## CompositeVideoBlitter namespace
The name space is in charge of generating the analog video signal.

```cpp
enum class VideoResolution_t{
    VIDEO_RES_NTSC_256x240P,
    VIDEO_RES_NTSC_320x240P,
    VIDEO_RES_NTSC_336x240P,
    VIDEO_RES_PAL_256x288P,
    VIDEO_RES_PAL_320x288P,
    VIDEO_RES_PAL_352x288P,
    VIDEO_RES_PAL_384x288P,
};

void setup_video(CompositeVideoBuffer& render_buffer);
// Initializes the video ISR using the buffer passed by the argument
// It is heavily recommended to use a scanout buffer in internal ram, due to the slow speeds of SPIRAM.
void set_buffer(CompositeVideoBuffer& render_buffer);
// Changes the video buffer without initializing the hardware pheriperals and ISR, must be the same resolution. Useful for double buffering in swap mode.
void VBlank();
// Awaits the caller function until Vblank
```

## CompositeGraphics class

```cpp
//Im just going to explain the main functions, there are other ones that are self explanatory (Line, clear, Rect, etc.)
void set_buffer(CompositeVideoBuffer& render_buffer);
// Sets the current buffer, does not clear it
void setFont(Font<CompositeGraphics> &font);
// Sets the current font, if not called, there wont be any fonts.
void setCursor(int x, int y);
// Set the cursor for the text, automaticly adjusts based on text, recommended to set every time text is printed
void print(const char *str, bool transparent_bg = true);
void drawRGB565(int x, int y, const uint16_t* image, uint16_t width, uint16_t height);
clear(CompositeColor color = CompositeColor{0, 128, 128})
```
## CompositeColor class
```cpp
//Defined as uint8_t Y, U, V;

// Default constructor (Black)
constexpr CompositeColor() : y(0), u(128), v(128) {}

// Direct YUV constructor
constexpr CompositeColor(uint32_t raw)
: y((raw >> 16) & 0xFF),
u((raw >> 8) & 0xFF),
v(raw & 0xFF) {}

static constexpr CompositeColor fromRGB(uint8_t r, uint8_t g, uint8_t b);
static constexpr CompositeColor fromRGBFast(uint8_t r, uint8_t g, uint8_t b); // Fast aproximation
tatic constexpr CompositeColor fromRGBFast565(uint16_t rgb);

#if RGB_LUT // LUT for rgb565, disabled by default.
inline constexpr auto rgb565_lut = makeRGB565LUT();
#endif
```

## AudioPWM class
```cpp
void begin(uint8_t pin, int sample_rate = 16000, uint8_t channel = 0, uint32_t pwm_freq = 62500);
uint32_t available(); // Remaining samples to be read
void set_buffer(const BUFFER_TYPE* buffer, uint32_t size);
```
## Buffer Helper class
```cpp
void setup(CompositeVideoBuffer& scanout_buffer, CompositeVideoBuffer& frame_buffer, CompositeGraphics& graphics);

void Swap(); //Swap buffers, without pushing or clearing its contents, ping pong buffering.
void Push(); // Copy the frame buffer onto the scanout buffer
void AutoSP(); // If both buffers are in Internal ram, Swap(), else Push().
```

## EBuffer class
Library for allocating memory buffers, with fallbacks to other memory storages (Internal or SPIRAM).
```cpp
enum class MemoryStorage_t{
    INTERNAL,
    SPIRAM,
    PREFER_INTERNAL,
    PREFER_SPIRAM,
    NONE
};
//Prefer types fall back to their counter part if failed, Ex: PREFER_INTERNAL -> SPIRAM.

enum class MemoryType_t{
    EXECUTABLE,
    BIT_SIZE_32,
    BIT_SIZE_8,
    DMA_CAPABLE,
    MEMORY_DEFAULT,
    IRAM_8BIT,
    RETENTION_DMA,
    MEMORY_RTCAM,
};

enum class MemoryResult_t{
    SUCCESFUL,
    NOT_PREFERRED,
    FAILED,
    NONE
};

MemoryResult_t init(uint32_t size, MemoryStorage_t storage, MemoryType_t type);
// Allocate the buffer
void deinit(); // free the buffer
void SetDestructorEnabled(bool enabled); // Disabled the constructor, might cause memory leaks if you dont know what you are doing!
```

## Credits
 - Marciot's [ESP32CompositeVideoColor](https://github.com/marciot/ESP32CompositeColorVideo) Standalone library extracted from rossmur
 - Rossmur's [ESP32_8_BIT](https://github.com/rossumur/esp_8_bit)
 - Bitluni [ESP32CompositeVideo](https://github.com/marciot/ESP32CompositeColorVideo)

## Licenses

<details>
<summary>Click to expand</summary>


### ESP32CompositeVideoPlus (Mejolov24)

```
Copyright (c) 2026, Guillermo Beckers

Permission to use, copy, modify, and/or distribute this software for
any purpose with or without fee is hereby granted, provided that the
above copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL
WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR
BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
SOFTWARE.
```

### ESP32CompositeColorVideo (marciot)

```
Copyright (c) 2021, Marcio Teixeira

Permission to use, copy, modify, and/or distribute this software for
any purpose with or without fee is hereby granted, provided that the
above copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL
WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR
BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
SOFTWARE.
```

### esp32-8-bit (rossumur, Peter Barrett)

```
Copyright (c) 2020, Peter Barrett

Permission to use, copy, modify, and/or distribute this software for
any purpose with or without fee is hereby granted, provided that the
above copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL
WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR
BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
SOFTWARE.
```

### ESP32CompositeVideo (Bitluni)

```
CC0. Do whatever you like with the code but I will be thankfull 
if you attribute me. Keep the spirit alive :-)

- bitluni
```
    