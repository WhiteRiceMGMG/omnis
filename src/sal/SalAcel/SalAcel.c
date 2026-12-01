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
/** @brief アクセル開度 */
uint8 g_u8SalAcelPct;

/** @brief アクセル補正有無 */
uint8 g_u8SalAcelFlg;

/** @} */

/*+++ internal variable, macros ++++++++++++++++++++++++++++++++++++++++++++++*/
/**
 * @name 内部公開変数・定数定義
 * @{
 */
/** @brief アクセルデッドバンド */
#define s_u8_ACELCRT_DEADBAND  ((uint8_t)((4.) / ((100.) / (256.) + 0.5)))

/** @brief アクセル開度 */
static uint8 s_u8SalAcelThlpctO;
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
#if ( PRINT_LOG_SETTING_CONF == PRINT_LOG_SETTING_VALID )
    vdgLogPrint( "start g_vdSalAceInit()" );
#endif
    s_u8SalAcelThlpctO  = (uint8)0;
    g_u8SalAcelPct = (uint8)0;
    g_u8SalAcelFlg = (uint8)OFF;

#if ( PRINT_LOG_SETTING_CONF == PRINT_LOG_SETTING_VALID )
    vdgLogArgPrint( "s_u8SalAcelThlpctO = %d", (uint32_t)s_u8SalAcelThlpctO );
    vdgLogArgPrint( "g_u8SalAcelPct = %d", (uint32_t)g_u8SalAcelPct );
    vdgLogArgPrint( "g_u8SalAcelFlg = %d", (uint32_t)g_u8SalAcelFlg );
#endif
}


/**
 * @brief   アクセル16ms入力
 * @par 処理タイミング
 *          16ms入力時
 */
uint8 g_vdSalAcel16msin( void )
{
#if ( PRINT_LOG_SETTING_CONF == PRINT_LOG_SETTING_VALID )
    vdgLogPrint( "start g_vdSalAcel16msin()" );
    vdgLogArgPrint( "input : s_u8SalAcelThlpctO = %d", (uint32_t)s_u8SalAcelThlpctO );
    vdgLogArgPrint( "input : g_u8SalAcelPct = %d", (uint32_t)g_u8SalAcelPct );
    vdgLogArgPrint( "input : g_u8SalAcelFlg = %d", (uint32_t)g_u8SalAcelFlg );
#endif

/* ↓削除予定 */
    uint8_t u8tAcelpct;
    uint8_t u8tAcelpctO;
    uint8_t u8tPctdelta;
    uint8_t u8tCrtflg;
/* ↑削除予定 */
    uint8 t_u8AcelPct;
    uint8 t_u8AcelPctO;
    uint8 t_u8PctDelta;
    uint8 t_u8Crtflg;
/* 以下編集予定 */

/* 以下はまだ編集してない。 */
    u8tAcelpct = u8gBios2bswifAcelthl;
    u8tAcelpctO = u8sSacelcrtThlpctO;

    if ( u8tAcelpct > u8g_MAX )
    {
        u8tAcelpct = u8g_MAX;
    }

    if ( u8tAcelpct >= u8tAcelpctO )
    {
        u8tPctdelta = u8tAcelpct - u8tAcelpctO;
    }
    else
    {
        u8tPctdelta = u8tAcelpctO - u8tAcelpct;
    }


    u8tCrtflg = (uint8_t)OFF;
    if ( u8tPctdelta <= u8s_ACELCRT_DEADBAND )
    {
        u8tCrtflg = (uint8_t)ON;
        u8tAcelpct = u8tAcelpctO;
    }

    u8sSacelcrtThlpctO = u8tAcelpct;
    u8gSacelcrtifThlpct = u8tAcelpct;
    u8gSacelcrtifCrtflg = u8tCrtflg;

#if ( PRINT_LOG_SETTING_CONF == PRINT_LOG_SETTING_VALID )
    vdgLogArgPrint( "output : u8sSacelcrtThlpctO = %d", (uint32_t)u8sSacelcrtThlpctO );
    vdgLogArgPrint( "output : u8gSacelcrtifThlpct = %d", (uint32_t)u8gSacelcrtifThlpct );
    vdgLogArgPrint( "output : u8gSacelcrtifCrtflg = %d", (uint32_t)u8gSacelcrtifCrtflg );
#endif

}

/*+++ internal function ++++++++++++++++++++++++++++++++++++++++++++++++++++++*/


/*+++ end of file ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
