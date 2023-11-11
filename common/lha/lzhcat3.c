/*
        ＬＺＨＣＡＴ３．Ｃ
            LHACCESS.H のテストプログラム

    指定したlzhファイルに格納された最初のファイルを、画面表示する
    （fread & fseek編）
*/
#include    <stdio.h>
#include    <malloc.h>
#include    <string.h>
#include    <time.h>
#include    <ctype.h>
#include    <stdlib.h>
#include    "lhaccess.h"


void main( int argc , char *argv[] )
{
    ROOT    root;
    char    buffer[16];
    unsigned long   filesize;
    int     ret;

    if( argc != 2 )
    {   fprintf( stderr,"LZH-file cat program\n" );
        fprintf( stderr,"usage : lzhcat3 <file1.lzh>\n" );
        exit( 1 );
    }

    ret = islzh( argv[1] );
    if( ret == 1 )
    {   printf( "書庫ファイルが見つかりません!!（%s）\n",argv[1] );
        exit( 1 );
    }
    else if( ret == 2 )
    {   printf( "このファイルは書庫ファイルではありません!!\n" );
        exit( 1 );
    }

    open_root( argv[1] , &root );       /*  書庫ファイルをオープン  */
    get_all_header( &root );

    fprintf( stderr,"------root information-------\n" );
    fprintf( stderr,"%s    %ld(bytes)\n",root.filename,root.filesize );
    fprintf( stderr,"first->%p    last->%p    now->%p\n\n",
                                    root.first,root.last,root.now );
    fprintf( stderr,"number->%d\n",root.number );

    if( lzh_fopen( &root , 1 )!=0 )
    {   fprintf( stderr,"「%s」には、１番目のファイルは存在しない.\n" );
        fprintf( stderr,"（全部で、%d 個のファイルがあります）\n",
                                                        root.number );
        exit( 1 );
    }

    fprintf( stderr,"----------- 「%s」 -----------\n\n",
                                                root.now->filename );

    filesize = root.now->filesize;

/*	lzh_display_status();
*/
    for ( int ReadSize=0; ReadSize<filesize; ReadSize+=16 ){
        lzh_fseek( ReadSize , SEEK_SET );  /* わざと16バイトおきにfseekさせてます */
        lzh_fread( buffer , 16 );
        for ( int n=0; n<16; n++ )
            putchar( buffer[n] );
    }
    close_root( &root );
}


