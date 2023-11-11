/*
		ＬＺＨＣＡＴ．Ｃ
			LHACCESS.H のテストプログラム

		指定したlzhファイルに格納されたファイルを、画面表示する（fgetc編）
*/
#include	<stdio.h>
#include	<malloc.h>
#include	<string.h>
#include	<time.h>
#include	<ctype.h>
#include	<stdlib.h>
#include	"lhaccess.h"


int main( int argc , char *argv[] )
{
	ROOT	root;
	int		ret,i;

	if( argc < 3 )
	{	fprintf( stderr,"LZH-file cat program\n" );
		fprintf( stderr,"usage : lzhcat <file1.lzh> <何番目を表示するか> <何番目> <何番目> ････" );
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

/*
	open_root( argv[1] , &root );
	get_all_header( &root );
*/

/*  	[↑]  本当は、↓みたいにエラーチェックしたほうがいいけど、
			　islzh でエラーが出なければ、ちゃんと存在する有効な書
			　庫なので、チェックは省いてもいいかもしんない				*/

	ret = open_root( argv[1] , &root );
	if( ret == 1 )
	{	printf( "書庫ファイルが見つかりません!!（%s）\n",argv[1] );
		close_root( &root );
		exit( 1 );
	}
	else if( ret == 2 )
	{	printf( "このファイルは書庫ファイルではありません!!\n" );
		close_root( &root );
		exit( 1 );
	}

	ret = get_all_header( &root );

	if( ret !=0 )
	{	printf( "書庫のアクセスに失敗!!（status=%d）\n",ret );
		close_root( &root );
		exit( 1 );
	}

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
		while( 1 )
		{	ret = lzh_fgetc();
			if( ret ==EOF )
				break;
			putchar( ret );
		}
	}
	close_root( &root );
	return 0;
}
