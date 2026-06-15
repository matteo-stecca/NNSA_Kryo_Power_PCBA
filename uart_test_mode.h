/* 
 * File:   uart_dy_test.h
 * Author: LELMS403
 *
 * Created on 26 settembre 2016, 14.46
 */

#ifndef UART_DY_TEST_H
#define	UART_DY_TEST_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>
    
    bit UART_TEST_MODE_rqst ();
    typedef enum
    {
        NO_TEST_MODE = 0,
        GO_TO_TEST_MODE,
                
        TEST_MODE_LAST,
    }e_test_mode_rqst;
    
    void UART_TEST_MODE_mng ();
    
    uint8_t UART_TEST_MODE_get_status ();
    typedef enum
    {
        TEST_MODE_STOP = 0,
        TEST_MODE_ON_GOING,
                
        TEST_MODE_STATUS_LAST
    }e_test_mode_status;


    //comandi riconosciuti dalla funzione display test mode
    #define DY_TEST_MODE_ALL_OFF         0
    #define DY_TEST_MODE_ALL_ON        255
    #define DY_TEST_MODE_SHORT_COFFEE   1
    #define DY_TEST_MODE_LONG_COFFEE    2
    #define DY_TEST_MODE_MILK           3   
    #define DY_TEST_MODE_DESCALE        4
    #define DY_TEST_MODE_CLEAN          5

    //maschere di filtro per il test mode carichi
    #define MASK_TEST_STOP_CMD      (UartTestParam.command & 0x0001)
    #define MASK_TEST_PUMP_CMD      (UartTestParam.command & 0x0002)
    #define MASK_TEST_HEATER_CMD    (UartTestParam.command & 0x0004)
    #define MASK_TEST_IFD_CMD       (UartTestParam.command & 0x0008)
    #define MASK_TEST_EV_CAFFE_CMD  (UartTestParam.command & 0x0010)
    #define MASK_TEST_EV_VAP_CMD    (UartTestParam.command & 0x0020)
    #define MASK_TEST_UI_CMD        (UartTestParam.command & 0x0040)
    #define MASK_TEST_MLS_CMD       (UartTestParam.command & 0x0080)
    
    
#ifdef	__cplusplus
}
#endif

#endif	/* UART_DY_TEST_H */

