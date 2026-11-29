#ifndef BUFFER_HELPER_H
    #define BUFFER_HELPER_H

#include <CompositeVideo.h>
#include <CompositeGraphics.h>

class BufferHelper{
    private:
    CompositeVideoBuffer* _scanout_buffer; // draw
    CompositeVideoBuffer* _frame_buffer; // push
    CompositeGraphics* _graphics;

    CompositeVideoBuffer* _buffers[2];
    bool _current_buffer = 0;
  
    public:
    void setup(CompositeVideoBuffer& scanout_buffer, CompositeVideoBuffer& frame_buffer, CompositeGraphics& graphics){
        _scanout_buffer = &scanout_buffer;
        _frame_buffer = &frame_buffer;
        _graphics = &graphics;
        _current_buffer = 1; // set frame buffer as current buffer
        _buffers[0] = _scanout_buffer;
        _buffers[1] = _frame_buffer;
    }

    CompositeVideoBuffer& GetCurrent(){return *_buffers[_current_buffer];}
    
    void Swap(){
        CompositeVideoBlitter::set_buffer(GetCurrent()); // enough memory for two internal buffers
        _current_buffer= !_current_buffer;
        _graphics->set_buffer(GetCurrent());
    }
    void Push(){
        _scanout_buffer->copyFromBuffer(GetCurrent());
    }

    void AutoSP(){ // auto Swap or Push based on memory storage type
        if(GetCurrent().memory_storage == MemoryStorage_t::INTERNAL){Swap();} // no push needed, just swaping buffers is enough, cycles saved.
        else{Push();} // push, SPIRAM is too slow for scanout buffer.
    }
};

#endif