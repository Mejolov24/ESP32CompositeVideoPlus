class CompositeVideoBuffer{
    VideoMode_t video_mode;
    public:
    EBuffer e_buffer;
    uint16_t* buffer = nullptr;
    uint16_t xres, yres;
    MemoryResult_t init(VideoResolution_t resolution, MemoryStorage_t storage) {
        video_mode = _video_modes[static_cast<uint8_t>(resolution)];
        uint32_t total_buffer_size = video_mode.height * video_mode.width * sizeof(uint16_t);
        xres = video_mode.width;
        yres = video_mode.height;
        MemoryResult_t result = e_buffer.init(total_buffer_size, storage, MemoryType_t::BIT_SIZE_8);
        buffer = e_buffer.buffer16;
        return result;
    }

    VideoMode_t getVideoMode(){return video_mode;}

    void deinit(){
        xres = 0;
        yres = 0;
        e_buffer.deinit();
    }
    ~CompositeVideoBuffer(){
        deinit();
    }
};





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