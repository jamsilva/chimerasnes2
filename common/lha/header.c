/*
	ＬＨａｒｃ／ＬＨａ　ヘッダアクセス関数
*/


static unsigned char READBYTE( FILE *fp )
{
	int		ret;

	if( (ret = fgetc( fp ))==EOF )
		fget_status = 1;
	return (ret);
}

static unsigned short READWORD( FILE *fp )
{
	unsigned short		ret;

	ret  = (unsigned short)READBYTE( fp );
	ret += (unsigned short)(READBYTE( fp )<<8);

	return (ret);
}

static unsigned long READDWORD( FILE *fp )
{
	unsigned long		ret;

	ret  = (unsigned long)READWORD( fp );
	ret += (unsigned long)(READBYTE( fp )<<16);
	ret += (unsigned long)(READBYTE( fp )<<24);

	return (ret);
}

/*
	lzhファイルのアクセス開始宣言
						== 1  : 書庫ファイルが見つからない（オープンエラー）
						== 2  : 書庫ファイルでない
*/
int open_root( char *lzh_filename , ROOT *root )
{
	int		c;
	unsigned long	seek_pointer;
	short	remain = SFX_SIZE;
	struct stat sst;

	root->first  = root->last = root->now = NULL;
	root->number = 0;

	strcpy( root->filename , lzh_filename );
	if( (root->fp = fopen( lzh_filename , "rb" ))==NULL )
		return (1);
	if(stat(lzh_filename, &sst)) {
		fclose(root->fp);
		return (1);
	}
	root->filesize = sst.st_size;
	fseek( root->fp,2,SEEK_SET );

	fget_status = 0;

	while( remain>0 )
	{	c=READBYTE( root->fp );
		remain--;
		if( fget_status != 0 )
			return (2);
rep:;	if( c!='-' )
			continue;

		c=READBYTE( root->fp );
		remain--;
		if( c!='l' )
			goto rep;

		c=READBYTE( root->fp );
		remain--;
		if( c!='z' && c!='h' )
			goto rep;

		READBYTE( root->fp );
		remain--;
		c=READBYTE( root->fp );
		remain--;
		if( c!='-' )
			goto rep;

		/*  ちゃんと 書庫ファイルだった場合  */
		seek_pointer = ftell( root->fp )-7;
		fseek( root->fp,seek_pointer,SEEK_SET );
		return (0);
	}
	return (2);
}

/*
	lzhファイル中の、n番目の書庫をオープンする（事前に open_root が必要）
*/
int lzh_fopen( ROOT *root , int n )
{
	root->now = get_LZHHDR( root , n );
	if( root->now == NULL )
		return (-1);
	decode_initilizing( root );
	return (0);
}

/*
	lzhファイル中の、「filename」をオープンする（事前に open_root が必要）
*/
int lzh_fopen2( ROOT *root , char *filename )
{
	root->now = get_LZHHDR2( root , filename );
	if( root->now == NULL )
		return (-1);
	decode_initilizing( root );
	return (0);
}


/*
	lzhファイルのアクセス終了宣言
*/
void close_root( ROOT *root )
{
	all_LZHHDR_free( root );
	fclose( root->fp );
	strcpy( root->filename , "closed" );
}
/*
	書庫ファイル内の全てのヘッダを解釈（ファイル一覧の取得）
	（今のファイルポインタ以降のファイルについて）
								==0.....正常終了
								==1.....ヘッダが壊れてる??
								==2.....ファイル読み込みエラー
								==4.....メモリ不足
*/
int get_all_header( ROOT *root )
{
	int		ret;

	do
	{	if( LZHHDR_alloc( root )!=0 )
			return (4);
		ret = header_analysis( root );
	} while( ret==0 );
	if( ret!=3 )
		return( ret );
	LZHHDR_free( root );
	return (0);
}

/*
	次の LZHHDR を確保する
			in  :	root
			out :	== 4　：　メモリ不足
*/
int LZHHDR_alloc( ROOT *root )
{
	LZHHDR	*ret;

	if( (ret=(LZHHDR *)MALLOC( sizeof(LZHHDR) ))==NULL )
		return  (4);

	if( root->first==NULL )			/*  一番最初に登録するヘッダの場合は、  */
		root->first = ret;			/*  rootに子としてリンクする  */
	else							/*  そうでない場合は、  */
		root->last->child = ret;	/*  親に子としてリンクする  */

	ret->parent = root->last;		/*  今作ったヘッダの親情報を設定  */
	ret->child  = NULL;				/*  今作ったヘッダの子は「なし(NULL)」  */
	root->last = root->now = ret;	/*  今作ったヘッダをrootの最終位置に設定 */
	root->number++;					/*  ファイルの登録数をインクリメント  */

	return (0);
}

/*
	最後の LZHHDR を開放する
*/
void LZHHDR_free( ROOT *root )
{
	LZHHDR	*tmp;

	tmp = root->last;					/*  開放する LZHHDR アドレスを退避  */

	if( (root->number--)==1 )
		root->first = root->last = NULL;
	else
	{	root->last = root->last->parent;	/*  last ２番目を last に */
		root->last->child = NULL;			/*  そのリンクを断ち切る  */
	}
	FREE( tmp );
	root->now = root->last;
}

/*
	全部の LZHHDR を開放する
*/
void all_LZHHDR_free( ROOT *root )
{
	while( root->number!=0 )
		LZHHDR_free( root );
}

/*
	今のファイルポインタにある書庫ヘッダを解釈して LZHHDR にセット
								==0.....正常終了
								==1.....ヘッダが壊れてる??（予約）
								==2.....ファイル読み込みエラー（EOF検出）
								==3.....ヘッダの終了マークを検出した
*/
int header_analysis( ROOT *root )
{
	unsigned int	hsize;			/*  （基本）ヘッダの大きさ  */
			 int	sum;			/*  （基本）ヘッダのチェックサム  */
			 char	method[6];		/*  圧縮法の種類  */
	unsigned long	skipsize;		/*  （基本）ヘッダ直後から、次のヘッダまで
										スキップするためのバイト数  */
	unsigned short	exh_size;		/*  （拡張）ヘッダの大きさ  */
	unsigned long	filesize;		/*  元のファイルサイズ  */
	unsigned int	_time,_date;	/*  ファイルの更新日時（レベル 0/1 用） */
	time_t			_timedate;		/*  ファイルの更新日時（レベル２用）  */
			 char	level;			/*  ヘッダのレベル  */
			 char	filename[200];	/*  ファイルネーム  */

	unsigned short	exh_tmp;		/*  拡張ヘッダ読み込み用テンポラリ  */

			 int	i;
	long	 seek_pointer;
			 char	c,*s;

	fget_status = 0;				/*  ファイルアクセス時のステータス  */
	exh_size = 0;					/*  拡張ヘッダ未使用時のサイズは０  */

	seek_pointer = ftell( root->fp );

	hsize     = READBYTE( root->fp );		/* 0 */

	if( hsize == 0 )
		return (3);

	sum = READBYTE( root->fp );		/* 1 */
	for( i=0;i<=4;i++ )
		method[i]=READBYTE( root->fp );		/* 2-6 */
	method[5] = '\0';
	skipsize  = READDWORD( root->fp );		/* 7-10 */
	filesize  = READDWORD( root->fp );		/* 11-14 */
	_time     = READWORD( root->fp );		/* 15-16 */
	_date     = READWORD( root->fp );		/* 17-18 */
				READBYTE( root->fp );		/* 19  (0x20) */
	level     = READBYTE( root->fp );		/* 20 */

	if( level != 2 )		/*  レベル 0,1 のときは、ファイル名解析  */
	{	s = filename;
		i = READBYTE( root->fp );
		while( i-- )
		{	c = READBYTE( root->fp );
			if( level == 0 && c=='\\' )
			{	s = filename;
				continue;
			}
			if( (s-filename)>100 )
				return (2);
			*(s++) = (char)toupper( c ); /*  ファイル名を無理やり大文字に  */
		}
		*s='\0';

		fseek( root->fp , seek_pointer + hsize , SEEK_SET );
		/*  ファイルポインタを基本ヘッダの最後から２バイト目ににセット  */
	}
	else					/*  レベル 2 のとき  */
	{	READBYTE( root->fp );
		READBYTE( root->fp );
		READBYTE( root->fp );
			/*  ３バイトだけスキップして、ファイルポインタ
								を基本ヘッダの最後から２バイト目ににセット  */
			/*	hsize += (sum<<8);   レベル２本来のヘッダサイズはこれ  */
		_timedate = _time + (_date<<16);
	}

	seek_pointer = ftell( root-> fp );

	/*  新たな seek_pointer ：データコアの先頭位置－２（レベル０）
							：拡張ヘッダ長が記されている位置（レベル１，２）
	*/

	if( level != 0 )
	{	while( 1 )
		{	if( fseek( root->fp , seek_pointer + exh_size , SEEK_SET )!=0 )
				return (2);
			exh_size += (exh_tmp = READWORD( root->fp ));
			if( exh_tmp == 0 )
				break;
			c = READBYTE( root->fp );
			if( c == 1 )  /*  ファイル名ヘッダ  */
			{	s = filename;

				i = exh_tmp - 3;  /*  ファイルの長さ  */
				if( i >100 )
					return (2); /*  ファイルネームが100文字越えるの異常  */
				while( i-- )
				{	c = READBYTE( root->fp );
					*(s++) = (char)toupper( c ); /*  ファイル名を無理やり大文字に  */
				}
				*s='\0';
			}
		}
	}

	if( fget_status !=0 )
	{	fget_status = 0;
		return (2);
	}

	root->now->pointer = seek_pointer+exh_size+2;
	root->now->coresize = skipsize - (exh_size*(level==1));


	seek_pointer += skipsize+2;		/*  次の基本ヘッダ位置  ぱおねこ変更  */
	if ( level==2 )	seek_pointer += exh_size;			/*  ぱおねこ変更  */

	if( fseek( root->fp , seek_pointer , SEEK_SET )!=0 )
		return (2);					/*  次のヘッダへの頭出しに失敗した場合  */

	strncpy( root->now->filename , filename , 13 );
	root->now->filename[13]='\0';	/*  ファイルネームは 13文字で打ち切り  */
	root->now->filesize = filesize;
	strcpy( root->now->method , method );

	return (0);
}

/*
	root で指定する書庫に格納されている、n（1～）番目の LZHHDR を取得する
								== NULL..ｎ番目はない
*/
LZHHDR *get_LZHHDR( ROOT *root , int n )
{
	LZHHDR	*ret;

	ret = root->first;

	while( --n )
		if( (ret = ret->child)==NULL )
			break;

	return (ret);
}

/*
	
*/
LZHHDR *get_LZHHDR2( ROOT *root , char *filename )
{
	LZHHDR	*ret;

	ret = root->first;

	while( 1 )
	{	if( strcmp( ret->filename , filename )==0 )
			break;
		if( (ret = ret->child)==NULL )
			break;
	}

	return (ret);
}
