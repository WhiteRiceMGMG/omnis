/*+++ abstraction ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/**
 * @file      SalAcel.c
 * @brief     モジュール処理本体
 * @details   モジュールの内部処理を実装する。
 * @ingroup   SalAcel
 *
 * @par ドメイン
 *            APL
 *
 * @author    agawa
 * @date      2026.11.29
 * @copyright (c) 2026 agawa
 *
 * @par 改訂履歴
 * | 日付       | 内容             |
 * |------------|------------------|
 * | YYYY.MM.DD | 新規作成         |
 *
 */

/*+++ include ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
#include "../../inc/common.h"

#if ( g_PRT_LOG_SETTING == g_PRT_LOG_VALID )
#include "../../ss/debug/log/print_log.h"
#endif

#include "../SalAcel.h"

/*+++ external variable ++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
/**
 * @name 外部公開変数・定数定義
 * @{
 */
/** @brief アクセル開度 [100/256] */
uint8 g_u8SalAcelPct;

/** @brief アクセル補正有無 [1] */
uint8 g_u8SalAcelFlg;

/** @} */

/*+++ internal variable, macros ++++++++++++++++++++++++++++++++++++++++++++++*/
/**
 * @name 内部公開変数・定数定義
 * @{
 */
/** @brief アクセルデッドバンド [100/256] */
#define s_u8_ACELCRT_DEADBAND  ((uint8)((4.) / ((100.) / (256.) + 0.5)))

/** @brief アクセル開度 [100/256] */
static uint8 s_u8SalAcelPctO;
/** @} */
/*+++ internal function prototype ++++++++++++++++++++++++++++++++++++++++++++*/

/*+++ external function ++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/**
 * @brief   アクセル初期化
 * @par 処理タイミング
 *          初期化時
 */
void g_vdSalAceInit( void )
{
#if ( g_PRT_LOG_SETTING == g_PRT_LOG_VALID )
    g_vdLogPrint( "start g_vdSalAceInit()" );
#endif
    s_u8SalAcelPctO  = (uint8)0;
    g_u8SalAcelPct = (uint8)0;
    g_u8SalAcelFlg = (uint8)OFF;

#if ( g_PRT_LOG_SETTING == g_PRT_LOG_VALID )
    g_vdLogArgPrint( "s_u8SalAcelPctO = %d", (uint32)s_u8SalAcelPctO );
    g_vdLogArgPrint( "g_u8SalAcelPct = %d", (uint32)g_u8SalAcelPct );
    g_vdLogArgPrint( "g_u8SalAcelFlg = %d", (uint32)g_u8SalAcelFlg );
#endif
}


/**
 * @brief   アクセル16ms入力
 * @par 処理タイミング
 *          16ms入力時
 */
uint8 g_vdSalAcel16msin( void )
{
#if ( g_PRT_LOG_SETTING == g_PRT_LOG_VALID )
    g_vdLogPrint( "start g_vdSalAcel16msin()" );
    g_vdLogArgPrint( "input : s_u8SalAcelPctO = %d", (uint32)s_u8SalAcelPctO );
    g_vdLogArgPrint( "input : g_u8SalAcelPct = %d", (uint32)g_u8SalAcelPct );
    g_vdLogArgPrint( "input : g_u8SalAcelFlg = %d", (uint32)g_u8SalAcelFlg );
#endif

    uint16 t_u16AcelAdc;
    uint16 t_u16AcelPct;
    uint8 t_u8AcelPct;
    uint8 t_u8AcelPctO;
    uint8 t_u8PctDelta;
    uint8 t_u8Crtflg;

    /* get acel adc value */
    t_u16AcelAdc = g_u16IoaGetAdc( g_ID_ADC_ACEL );

    /* convert 100/65536 → 100/256 */
    t_u8AcelPct = (uint8)(t_u16AcelAdc >> 8U);

    
    if ( t_u8AcelPct > s_u8SalAcelPctO )
    {
        t_u8PctDelta = t_u8AcelPct - s_u8SalAcelPctO;
    }
    else
    {
        t_u8PctDelta = s_u8SalAcelPctO - t_u8AcelPct;
    }

    t_u8CrtFlg = (uint8)OFF;
    if ( t_u8PctDelta <= s_u8_ACELCRT_DEADBAND )
    {
        t_u8CrtFlg = (uint8)ON;
        u8tAcelPct = s_u8SalAcelPctO;
    }

    s_u8SalAcelPctO = t_u8AcelPct;
    g_u8SalAcelPct = t_u8AcelPct;
    g_u8SalAcelFlg = t_u8CrtFlg;

#if ( g_PRT_LOG_SETTING == g_PRT_LOG_VALID )
    g_vdLogArgPrint( "output : s_u8SalAcelPctO = %d", (uint32)s_u8SalAcelPctO );
    g_vdLogArgPrint( "output : g_u8SalAcelPct = %d", (uint32)g_u8SalAcelPct );
    g_vdLogArgPrint( "output : g_u8SalAcelFlg = %d", (uint32)g_u8SalAcelFlg );
#endif
}

/*+++ internal function ++++++++++++++++++++++++++++++++++++++++++++++++++++++*/


/*+++ end of file ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
