/**
 * \author Mr.Nobody
 * \file Crc.h
 * \ingroup Crc
 * \brief Crc module common functionality header file.
 *
 * This file contains the common functionality used internally by the module,
 * and shall provide interface between the module and the application.
 *
 */

#ifndef CRC_CRC_H
#define CRC_CRC_H

#ifdef __cplusplus
extern "C" {
#endif

/* ============================= INCLUDES =================================== */
#include "Crc_Types.h"                      /* Module types definitions       */
#include "Rcc_Types.h"                      /* RCC peripheral identification  */
/* ============================= TYPEDEFS =================================== */

/** \brief CRC peripheral configuration item */
typedef struct
{
    CRC_TypeDef    *PeriphReg; /**< Peripheral registers           */
    rcc_PeriphId_t  PeriphRcc; /**< RCC peripheral identification  */
}   crc_PeriphConfig_t;


/** \brief Input data size configuration item */
typedef struct
{
    crc_DataCnt_t   ItemSize;   /**< Size of one data item in bytes                       */
    uint32_t        ItemBits;   /**< Size of one data item in bits                        */
    crc_DataCnt_t   GroupCnt;   /**< Count of items grouped to one 32-bit data register write */
}   crc_InputSizeConfig_t;


/** \brief Bit swap step of bit reversal */
typedef struct
{
    uint32_t    Mask;       /**< Mask of lower part of swapped bit groups */
    uint32_t    Shift;      /**< Size of swapped bit group                */
}   crc_ReverseStep_t;


/** \brief DMA handlers of one CRC peripheral (registered in DMA module) */
typedef struct
{
    dma_IsrCallback_t TransferCpltIsr;  /**< Transfer complete handler */
    dma_IsrCallback_t HalfTransferIsr;  /**< Half transfer handler     */
    dma_IsrCallback_t ErrorIsr;         /**< Transfer error handler    */
}   crc_DmaIsrConfig_t;


/** \brief Runtime context of one CRC peripheral */
typedef struct
{
    crc_FunctionState_t             InitState;          /**< Peripheral was initialized by \ref Crc_Init          */
    crc_FunctionState_t             ClockState;         /**< Peripheral clock is enabled                          */
    crc_FunctionState_t             DmaState;           /**< Non-blocking calculation is configured               */
    volatile crc_TransferState_t    XferState;          /**< Non-blocking calculation state                       */
    crc_Data_t                      InitValue;          /**< Initial value (emulated by SW)                       */
    crc_DataOrder_t                 InputOrder;         /**< Input data bit order (emulated by SW)                */
    crc_DataOrder_t                 OutputOrder;        /**< Output data bit order (emulated by SW)               */
    crc_InputSize_t                 InputSize;          /**< Input data item size                                 */
    crc_FunctionState_t             TransferCpltState;  /**< Transfer complete user callback is enabled           */
    crc_FunctionState_t             HalfTransferState;  /**< Half transfer user callback is enabled               */
    crc_CalcCompleteIsr_t          *TransferCpltIsr;    /**< Transfer complete user callback                      */
    crc_CalcCompleteIsr_t          *HalfTransferIsr;    /**< Half transfer user callback                          */
    crc_FunctionState_t             TransferErrorState; /**< Transfer error user callback is enabled              */
    crc_TransferErrorIsr_t         *TransferErrorIsr;   /**< Transfer error user callback                         */
}   crc_PeriphContext_t;


/** \brief DMA stream used by the peripheral */
typedef struct
{
    crc_FunctionState_t Initialized; /**< DMA stream was initialized for the peripheral */
    crc_DmaPeriphId_t   PeriphId;    /**< Initialized DMA peripheral                    */
    crc_DmaChannelId_t  ChannelId;   /**< Initialized DMA stream                        */
}   crc_DmaChannelState_t;

/* ========================= SYMBOLIC CONSTANTS ============================= */

/* ========================= EXPORTED MACROS ================================ */

/* ========================= EXPORTED VARIABLES ============================= */

/* ======================== EXPORTED FUNCTIONS ============================== */

#ifdef __cplusplus
}
#endif

#endif /* CRC_CRC_H */
