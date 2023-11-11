/*
		ＬＺＨＣＡＴ２．Ｃ
			LHACCESS.H のテストプログラム

		指定したlzhファイルに格納されたファイルを、画面表示する（fread編）
*/
#include	<stdio.h>
#include	<malloc.h>
#include	<string.h>
#include	<time.h>
#include	<ctype.h>
#include	<stdlib.h>
#include	"lhaccess.h"


void main( int argc , char *argv[] )
{
	ROOT	root;
	char	*buffer;
	char	*tmp;
	unsigned long	filesize,tmp2;
	int		ret,i;

	if( argc < 3 )
	{	fprintf( stderr,"LZH-file cat program\n" );
		fprintf( stderr,"usage : lzhcat2 <file1.lzh> <filename1> [file2] [file3]････" );
		exit( 1 );
	}

	ret = islzh( argv[1] );
	if( ret == 1 )
	{	printf( "書庫ファイルが見つかりません!!（%s）\n",argv[1] );
		exit( 1 );
	}
	else if( ret == 2 )
	{	printf( "このファイルは書庫ファイルではありません!!\n" );
		exit( 1 );
	}

	open_root( argv[1] , &root );		/*  書庫ファイルをオープン  */
	get_all_header( &root );

	fprintf( stderr,"------root information-------\n" );
	fprintf( stderr,"%s    %ld(bytes)\n",root.filename,root.filesize );
	fprintf( stderr,"first->%p    last->%p    now->%p\n\n",root.first,root.last,root.now );
	fprintf( stderr,"number->%d\n",root.number );

	for( i=2;i<argc;i++ )
	{	if( lzh_fopen( &root , atoi(argv[i]) )!=0 )
		{	fprintf( stderr,"「%s」には、%s番目のファイルは存在しない.\n",argv[1],argv[i] );
			fprintf( stderr,"（全部で、%d 個のファイルがあります）\n",root.number );
			exit( 1 );
		}

		fprintf( stderr,"----------- 「%s」 -----------\n\n",root.now->filename );

		filesize = root.now->filesize;
		buffer = malloc( filesize );
		if( buffer == NULL )
		{	fprintf( stderr , "メモリが足らないぉ\n" );
			exit( 1 );
		}

		if( (tmp2=lzh_fread( buffer , filesize ))!=filesize )
			fprintf( stderr , "ファイル読み込み（展開??）エラーだぉ\n"
				"サイズ：（%ld/%ld）\n",tmp2,filesize );

		else
		{
			tmp = buffer;
			while( filesize-- )
				putchar( *tmp++ );
		}
		free( buffer );
	}
	close_root( &root );
}
