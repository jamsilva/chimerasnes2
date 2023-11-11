/*
		LHACCESS のテストプログラム
			ROOT , LZHHDR 情報の確認などにご利用下さい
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
	LZHHDR	*tmp;
	int		i,ret,n;

	if( argc == 1 )
	{	printf( "LZH-file header lister\n" );
		printf( "usage : lister <file1> <file2> ･･･" );
		exit( 1 );
	}
	for( i=1;i<argc;i++ )
	{	ret = islzh( argv[i] );
		if( ret == 1 )
		{	printf( "書庫ファイルが見つかりません!!（%s）\n",argv[i] );
			continue;
		}
		else if( ret == 2 )
		{	printf( "このファイルは書庫ファイルではありません!!\n" );
			continue;
		}

		open_root( argv[i] , &root );		/*  書庫ファイルをオープン  */
		get_all_header( &root );

/*  	[↑]  本当は、↓みたいにエラーチェックしたほうがいいけど、
			　islzh でエラーが出なければ、ちゃんと存在する有効な書
			　庫なので、チェックは省いてもいいかもしんない				*/

/*		ret = open_root( argv[i] , &root );
		if( ret == 1 )
		{	printf( "書庫ファイルが見つかりません!!（%s）\n",argv[i] );
			close_root( &root );
			continue;
		}
		else if( ret == 2 )
		{	printf( "このファイルは書庫ファイルではありません!!\n" );
			close_root( &root );
			continue;
		}

		ret = get_all_header( &root );

		if( ret !=0 )
		{	printf( "書庫のアクセスに失敗!!（status=%d）\n",ret );
			close_root( &root );
			continue;
		}
*/

		printf( "------root information-------\n" );
		printf( "%s    %ld(bytes)\n",root.filename,root.filesize );
		printf( "first->%p    last->%p    now->%p\n",root.first,root.last,root.now );
		printf( "number->%d\n",root.number );

		for( n=1;n<=root.number;n++ )
		{	tmp = get_LZHHDR( &root , n );
			if( tmp==NULL )
				printf( "間違い ^^;\n" );
			printf( "%4d:%15s %12lu(stored:%12lu)  seek_pointer->%lx\n",n,tmp->filename,tmp->filesize,tmp->coresize,tmp->pointer );
			printf( "    : parent->%p   self_pointer->%p  child->%p\n\n",tmp->parent,tmp,tmp->child );
		}
		close_root( &root );
	}
}
