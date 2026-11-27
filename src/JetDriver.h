#ifndef JET_DRIVER_H
    #define JET_DRIVER_H
    #include <Arduino.h>
    #include <Jet.hpp>
    #include <EBuffer.h>
    #include <JetConfig.hpp>
    #include <CompositeVideo.h>

#ifndef RENDER_DIVIDER
    #define RENDER_DIVIDER 8
#endif

enum class JetResult_t{
    ZBUFFER_FAILED,
    FRAMEBUFFER_FAILED,
    ALL_FAILED,
    SUCCESFUL
};

class JetBuffer{
    public:
    EBuffer frame_buffer;
    EBuffer z_buffer;
    uint16_t width = 0;
    uint16_t height = 0;
    uint16_t frame_buffer_width = 0;
    uint16_t frame_buffer_height = 0;

    JetResult_t init(uint16_t xres, uint16_t yres, MemoryStorage_t frame_buffer_type, MemoryStorage_t z_buffer_type){
        uint32_t z_buffer_size = 0;
        uint32_t frame_buffer_size = 0;
        width = xres;
        height = yres;

        #if HALF_WIDTH_BUFFERS
            frame_buffer_size = (xres / 2) * yres * sizeof(uint16_t);
            z_buffer_size = (xres / 2) * yres * sizeof(uint16_t);
            frame_buffer_width = xres / 2;
        #else
            frame_buffer_width = xres;
            frame_buffer_size = xres * yres * sizeof(uint16_t);
            z_buffer_size = xres * yres * sizeof(uint16_t);
        #endif
        frame_buffer_height = yres;

        #ifdef Z_BUFFERING
        
        #endif

        if (frame_buffer.memory_storage == MemoryStorage_t::NONE) {
            #ifdef Z_BUFFERING
                if (z_buffer.memory_storage == MemoryStorage_t::NONE) return JetResult_t::ALL_FAILED;
            #endif
            return JetResult_t::FRAMEBUFFER_FAILED;
        }

        #ifdef Z_BUFFERING
            if (z_buffer.memory_storage == MemoryStorage_t::NONE) return JetResult_t::ZBUFFER_FAILED;
        #endif

        return JetResult_t::SUCCESFUL;
    }
    
};

class JetDriver{
    public:
    Scene* create_scene(JetBuffer& buffer) {
        return new Scene(buffer.frame_buffer.buffer16 , buffer.z_buffer.buffer16, buffer.width, buffer.height);
    }
    void delete_scene(Scene* scene) {
        delete scene;
    }

    void render(JetBuffer& buffer){

        for (int y = 0; y < buffer.height; y++){
            const uint16_t* src;

        #if FIELD_BUFFERS
                const int physRow = y >> 1;
        #else
                const int physRow = y;
        #endif

        #if HALF_WIDTH_BUFFERS
            src = buffer.frame_buffer + physRow * (buffer.width / 2);
            for (int x = 0; x < buffer.width; x++)
            {
                const uint16_t rgb = src[x >> 1];
                CompositeVideoBlitter::set_pixel(x,y,rgb565_lut[rgb]);
            }
        #else
                src = buffer.frame_buffer.buffer16 + physRow * buffer.width;

                for (int x = 0; x < buffer.width; x++)
                {
                    const uint16_t rgb = src[x];
                    CompositeVideoBlitter::set_pixel(x,y,rgb565_lut[rgb]);
                }
        #endif
        }
    }


    void render422(JetBuffer& buffer){

        for (int y = 0; y < buffer.height; y++){
            const uint16_t* src;

        #if FIELD_BUFFERS
                const int physRow = y >> 1;
        #else
                const int physRow = y;
        #endif

        #if HALF_WIDTH_BUFFERS
            src = buffer.frame_buffer + physRow * (buffer.width / 2);
            for (int x = 0; x < buffer.width; x++){
				const uint16_t rgb = src[x >> 1];
				const CompositeColor c = rgb565_lut[rgb];

				CompositeVideoBlitter::double_dot422(x, y, c, c);
            }
        #else
                src = buffer.frame_buffer.buffer16 + physRow * buffer.width;

                for (int x = 0; x < buffer.width; x += 2){
                    const uint16_t rgb = src[x];
                    const CompositeColor c0 = rgb565_lut[src[x]];
                    const CompositeColor c1 = rgb565_lut[src[x + 1]];
                    CompositeVideoBlitter::double_dot422(x,y,c0,c1);
                }
        #endif
        }
    }

int current_line = 0;

void renderScanlinePacked(JetBuffer& buffer){
        if(current_line >= buffer.height){
            current_line = 0;
        }
        int target_line = current_line + (buffer.height / RENDER_DIVIDER);
        if (target_line > buffer.height) target_line = buffer.height;


        for (current_line; current_line < target_line; current_line++){
            const uint16_t* src;

        #if FIELD_BUFFERS
                const int physRow = current_line >> 1;
        #else
                const int physRow = current_line;
        #endif

        #if HALF_WIDTH_BUFFERS
            src = buffer.frame_buffer + physRow * (buffer.width / 2);
            for (int x = 0; x < buffer.width; x++)
            {
                const uint16_t rgb = src[x >> 1];
                CompositeVideoBlitter::set_pixel(x,current_line,rgb565_lut[rgb]);
            }
        #else
                src = buffer.frame_buffer.buffer16 + physRow * buffer.width;

                for (int x = 0; x < buffer.width; x++)
                {
                    const uint16_t rgb = src[x];
                    CompositeVideoBlitter::set_pixel(x,current_line,rgb565_lut[rgb]);
                }
        #endif
        }
}
void renderScanlineCore(bool core,JetBuffer& buffer)
{
	const int half_height = buffer.height / 2;

	int start_line = core ? 0 : half_height;
	const int target_line = core ? half_height : buffer.height;


        for (start_line; start_line < target_line; start_line++){
            const uint16_t* src;

        #if FIELD_BUFFERS
                const int physRow = start_line >> 1;
        #else
                const int physRow = start_line;
        #endif

        #if HALF_WIDTH_BUFFERS
            src = buffer.frame_buffer + physRow * (buffer.width / 2);
            for (int x = 0; x < buffer.width; x++)
            {
                const uint16_t rgb = src[x >> 1];
                CompositeVideoBlitter::set_pixel(x,start_line,rgb565_lut[rgb]);
            }
        #else
                src = buffer.frame_buffer.buffer16 + physRow * buffer.width;

                for (int x = 0; x < buffer.width; x++)
                {
                    const uint16_t rgb = src[x];
                    CompositeVideoBlitter::set_pixel(x,start_line,rgb565_lut[rgb]);
                }
        #endif
        }
}

};

#endif