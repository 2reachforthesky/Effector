#ifndef _log_hpp
#define _log_hpp

#include <stdint.h>

enum class LogKind : uint8_t
{
    BootDone,       
    AudioFound,     
    AudioNotFound,  
    UsbLost,        
    Dropout,        
    EffectOnOff,    
    Param,          
    Volume,       
    Mode,           
    Latency,        
    ProcTime,       
    ClickTimeout,  
    Debug,          
};

struct LogRecord
{
    uint64_t time_us;   
    LogKind  kind;      
    int32_t  a;         
    int32_t  b;      
    int32_t  c;         
};

typedef void (*LogWriteFunc) (const char *text, int length);

class Log
{
public:
    static void Init (LogWriteFunc write);

    static bool Push (LogKind kind, int32_t a = 0, int32_t b = 0, int32_t c = 0);

    static void Flush (int max_records = 1);

    static uint32_t DroppedCount (void);
};

#endif