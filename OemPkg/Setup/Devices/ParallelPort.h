#ifdef SETUP_DATA_DEFINITION
UINT8   ParallelPort ; // Step2. Have ported function , wait for verifying
UINT8   ParallelPortMode ; // Step2. Have ported function , wait for verifying
UINT8   ParallelEppVer ; // Step2. Have ported function , wait for verifying
UINT8   ParalleEcpDma ; // Step2. Have ported function , wait for verifying
UINT8   ParallelIrq ; // Step2. Have ported function , wait for verifying
#endif

#ifndef __OEM_SETUP_DEVICES_PARALLEL_PORT_H__
#define __OEM_SETUP_DEVICES_PARALLEL_PORT_H__

#define VALUE_PARALLEL_PORT_DISABLED    6
#define VALUE_PARALLEL_PORT_378         0
#define VALUE_PARALLEL_PORT_278         1
#define VALUE_PARALLEL_PORT_3BC         2

#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        ParallelPortDisabled    = VALUE_PARALLEL_PORT_278,
        ParallelPort378         = VALUE_PARALLEL_PORT_378,
        ParallelPort278         = VALUE_PARALLEL_PORT_278,
        ParallelPort3BC         = VALUE_PARALLEL_PORT_3BC
} PARALLEL_PORT_VALUE ;
#endif

#define VALUE_PARALLEL_MODE_EPP      1
#define VALUE_PARALLEL_MODE_ECP      2
#define VALUE_PARALLEL_MODE_ECPEPP   3
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)    
typedef enum {
        ParallelModeEpp      = VALUE_PARALLEL_MODE_EPP,
        ParallelModeECP      = VALUE_PARALLEL_MODE_ECP,
        ParallelModeECPEPP   = VALUE_PARALLEL_MODE_ECPEPP
} PARALLEL_MODE ;
#endif

#define VALUE_PARALLEL_EPP_VER_1_9  0
#define VALUE_PARALLEL_EPP_VER_1_7  1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)    
typedef enum {
        ParallelEppVer_1_9  = VALUE_PARALLEL_EPP_VER_1_9,
        ParallelEppVer_1_7  = VALUE_PARALLEL_EPP_VER_1_7
} PARALLEL_EPP_VER ;
#endif

#define VALUE_DMACHANNEL_DMA3   1
#define VALUE_DMACHANNEL_DMA1   0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)    
typedef enum {
        DMAChannel_DMA3   = VALUE_DMACHANNEL_DMA3,
        DMAChannel_DMA1   = VALUE_DMACHANNEL_DMA1
} ECPModeDMAChannel ;
#endif

#define VALUE_PARALLEL_IRQ5   0
#define VALUE_PARALLEL_IRQ7   1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)    
typedef enum {
        ParallelIrq5   = VALUE_PARALLEL_IRQ5,
        ParallelIrq7   = VALUE_PARALLEL_IRQ7
} PARALLEL_IRQ ;
#endif

#endif 
