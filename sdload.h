//
// sdload.h
//

#ifndef _SDLOAD_H_
#define _SDLOAD_H_

#include <circle/actled.h>
#include <circle/types.h>
#include <SDCard/emmc.h>
#include <fatfs/ff.h>

#define MAX_PATCHES     8

#define DRIVE 	 "SD:"

class CInterruptSystem;
class CTimer;

class CSDLoad
{
public:
    CSDLoad(CInterruptSystem* pInterrupt, CTimer* pTimer);
	
	bool Initialize();                 	// Mount and read file from SD
    
    const char* GetPatchBuffer(unsigned index) const { return m_patchBuffer[index]; }
    unsigned GetPatchBufferSize(unsigned index) const { return m_patchBufferSize[index]; }
    unsigned GetPatchCount() const { return m_patchCount; }
            
    bool LoadPatches();
	
private:
    CEMMCDevice m_EMMC;
    FATFS       m_FileSystem;
    CActLED          m_ActLED;
    
    static const unsigned MAX_BUFFER_SIZE = 4096; //4kb max text size
    char m_patchBuffer[MAX_PATCHES][MAX_BUFFER_SIZE];
    unsigned m_patchBufferSize[MAX_PATCHES];
    unsigned m_patchCount;
};

#endif
