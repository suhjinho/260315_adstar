#include "adstar.h"

BOOL my_touchinput( EGL_MSG* pMsg );

extern SURFACE* surf_close_72_pressed;
extern SURFACE* surf_close_72;
extern EGL_HANDLE hWin_Intro;

static EGL_HANDLE play_btn;
static EGL_HANDLE select_btn;
static EGL_HANDLE mp3_list;
static EGL_HANDLE volume;
EGL_HANDLE hBtnExit;

static WAVE* soundfile;

static void exit_btn_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
        egl_window_show( hWin_Intro, TRUE );
    }
}


#define MAX_FILE_NUM 128
static struct fileinfo
{
    char fname[_MAX_LFN + 1];
    int fsize;
    bool bDir;
} fileinfolist[MAX_FILE_NUM ];

static int compareName( const void *arg1, const void *arg2 )
{
    struct fileinfo* f1;
    struct fileinfo* f2;
    f1 = ( struct fileinfo * )arg1;
    f2 = ( struct fileinfo * )arg2;
    if( f1->bDir ^ f2->bDir )
    {
        if( f1->bDir )
            return -1;
        else
            return 1;
    }
    else
    {
        return strcmp( f1->fname, f2->fname );
    }
}

static int totalitemcnt = 0;
static int totaldircnt = 0;
static int cursel = 0;
static int viewstart = 0;


static void insertfile( char* fname, int size )
{
    if( totalitemcnt >= MAX_FILE_NUM )
        return;
    strcpy( fileinfolist[totalitemcnt].fname, fname );
    fileinfolist[totalitemcnt].fsize = size;
    fileinfolist[totalitemcnt].bDir = false;
    totalitemcnt ++;
}

static void insertdir( char* fname )
{
    if( totalitemcnt >= MAX_FILE_NUM )
        return;
    if( strcmp( fname, "." ) == 0 )
        return;
    strcpy( fileinfolist[totalitemcnt].fname, fname );
    fileinfolist[totalitemcnt].bDir = true;
    totalitemcnt ++;
    totaldircnt++;
}

static FRESULT popluate ( char* path )
{
    FRESULT res;
    FILINFO fno;
    DIR dir;
    int i;
    char *fn;
    totaldircnt = totalitemcnt = cursel = viewstart = 0;
#if _USE_LFN
    static char lfn[_MAX_LFN + 1];
    fno.lfname = lfn;
    fno.lfsize = sizeof( lfn );
#endif
    res = f_opendir( &dir, path );
    if ( res == FR_OK )
    {
        i = strlen( path );
        for ( ;; )
        {
            res = f_readdir( &dir, &fno );
            if ( res != FR_OK || fno.fname[0] == 0 ) break;
#if _USE_LFN
            fn = *fno.lfname ? fno.lfname : fno.fname;
#else
            fn = fno.fname;
#endif
            if ( fno.fattrib & AM_DIR )
            {
                insertdir( fn );
            }
            else
            {
                insertfile( fn, fno.fsize );
            }
        }
    }
    qsort( &fileinfolist[0], totalitemcnt, sizeof( struct fileinfo ), compareName );
    return res;
}

static void item_add()
{
    int i = 0;
    for( i = 0; i < totalitemcnt; i++ )
    {
        egl_listbox_additem( mp3_list, fileinfolist[i].fname );
    }
    egl_listbox_set_textalign( mp3_list, EGL_ALIGN_LEFT );
}

static void select_callback( EGL_HANDLE h, int event )
{
    char* text;
    int index;
    if( event == BTN_CLICKED )
    {
        text = ( char* )egl_listbox_get_sel_item( mp3_list, &index );
        if( index < totaldircnt )
        {
            DEBUGPRINTF( "%s\r\n", text );
            f_chdir( text );
            egl_listbox_alldelitem( mp3_list );
            popluate( "" );
            DEBUGPRINTF( "%s\r\n", text );
            item_add();
            DEBUGPRINTF( "%s\r\n", text );
        }
        else
        {
            egl_toggle_image_set_on( play_btn, FALSE );
            if( strstr( text, ".mp3" ) != 0 )
            {
                if( !sound_isplay( soundfile ) )
                {
                    soundfile = sound_loadmp3( text );
                    sound_play( soundfile );
                    DEBUGPRINTF( "%s\r\n", text );
                }
            }
            else if( strstr( text, ".wav" ) != 0 )
            {
                if( !sound_isplay( soundfile ) )
                {
                    soundfile = sound_loadwav( text );
                    sound_play( soundfile );
                    DEBUGPRINTF( "%s\r\n", text );
                }
            }
            else
            {
                egl_show_messagebox( "Not Sound File.", MB_OK, my_touchinput );
            }
        }
    }
}

static void play_callback( EGL_HANDLE h, int event )
{
    char* text;
    int index;
    if( event == TOGGLE_IMAGE_OFF )
    {
        text = ( char* )egl_listbox_get_sel_item( mp3_list, &index );
        if( strstr( text, ".mp3" ) != 0 )
        {
            if( !sound_isplay( soundfile ) )
            {
                soundfile = sound_loadmp3( text );
                sound_play( soundfile );
                DEBUGPRINTF( "%s\r\n", text );
            }
            egl_toggle_image_set_on( h, FALSE );
        }
        else if( strstr( text, ".wav" ) != 0 )
        {
            if( !sound_isplay( soundfile ) )
            {
                soundfile = sound_loadwav( text );
                sound_play( soundfile );
                DEBUGPRINTF( "%s\r\n", text );
            }
            egl_toggle_image_set_on( h, FALSE );
        }
        else
        {
            egl_show_messagebox( "Not Sound File.", MB_OK, my_touchinput );
        }
    }
    else if( event == TOGGLE_IMAGE_ON )
    {
        if( sound_isplay( soundfile ) )
        {
            sound_stop( soundfile );
            sound_release( soundfile );
            egl_toggle_image_set_on( h, TRUE );
        }
    }
}

static void volume_callback( EGL_HANDLE h, int event )
{
    int volume = 0;
    if( event == SLR_CLICKED )
    {
        volume = egl_slider_get_pos( h );
        switch( volume )
        {
        case 0:
            sound_vol( 0xaf );
            break;
        case 1:
            sound_vol( 0xdf );
            break;
        case 2:
            sound_vol( 0xef );
            break;
        case 3:
            sound_vol( 0xff );
            break;
        default:
            break;
        }
    }
}

EGL_HANDLE mp3player_init()
{
    EGL_HANDLE hWin = egl_create_window( "Main Window" );	// create window
    SURFACE* mp3bg = loadbmp( "mp3_bg.bmp" );
    egl_window_set_bg( hWin, mp3bg );
    SURFACE* sel_untouch = loadpng( "Button-Blank-Blue-icon.png" );
    SURFACE* sel_touch = loadpng( "Button-Blank-Gray-icon.png" );
    select_btn = egl_create_image_button( sel_untouch, sel_touch, 250, 360, 72, 72 ); // create image button
    egl_image_button_callback( select_btn, select_callback );
    SURFACE* play = loadpng( "Button-Play-icon.png" );
    SURFACE* stop = loadpng( "Button-Stop-icon.png" );
    play_btn = 	egl_create_toggle_image( stop, play, 330, 360, 72, 72 );	 // create toggle button
    egl_toggle_image_callback( play_btn, play_callback );
    mp3_list = egl_create_listbox( 280, 50, 245, 185, FALSE ); // create listbox
    egl_listbox_set_scrollwidth( mp3_list, 40 );
    popluate( "" );
    item_add();
    volume = egl_create_slider( 420, 360, 130, 60, 4, TICK_BOTH, FALSE ); // create slider
    egl_slider_set_tickcolor( volume, MAKE_COLORREF(0, 0, 0) );
    egl_slider_set_transparent( volume, TRUE );
    egl_slider_callback( volume, volume_callback );
    egl_slider_set_pos( volume, 4 );
    egl_window_add_object( hWin, select_btn );
    egl_window_add_object( hWin, play_btn );
    egl_window_add_object( hWin, mp3_list );
    egl_window_add_object( hWin, volume );
    hBtnExit = egl_create_image_button( surf_close_72, surf_close_72_pressed, 700, 400, 72, 72 );
    egl_image_button_callback( hBtnExit, exit_btn_callback );
    egl_window_add_object( hWin, hBtnExit );
    return hWin;
}


void mp3plyer_proc()
{
    if( !sound_isplay( soundfile ) )
    {
        egl_toggle_image_set_on( play_btn, TRUE );
    }
}
