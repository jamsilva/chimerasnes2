/*	:
	:		.LZS / .LZH アクセスライブラリ  ヘッダファイル
	:
	:				Version 0.98c  1993.10.13    by  しんき
*/

#ifndef	LZH_ACCESS_HEADER
#define LZH_ACCESS_HEADER

/******************/
/*  構造体の定義  */
/******************/

typedef	struct tag_tmp {
				 char	filename[14];	/*  ファイル名  */
				 char	method[6];		/*  圧縮形式  */
		unsigned long	filesize;		/*  展開後ファイルサイズ  */
				 long	pointer;		/*  データコア先頭位置(fseek用)  */
		unsigned long	coresize;		/*  圧縮前ファイルサイズ  */
		struct tag_tmp	*parent;		/*  前の構造体へのポインタ  */
		struct tag_tmp	*child;			/*  次の構造体へのポインタ  */
		}	LZHHDR;

typedef	struct {
				char	filename[1024];	/*  書庫ファイル名  */
				long	filesize;		/*  書庫ファイルサイズ  */
				LZHHDR	*first;			/*  最初のヘッダデータ位置  */
				LZHHDR	*now;			/*  現在のヘッダデータ位置  */
				LZHHDR	*last;			/*  最後のヘッダデータ位置  */
				int		number;			/*  書庫の持ってるファイル数  */
				FILE	*fp;			/*  書庫のファイルポインタ  */
				int		status;			/*  ステータス（あんま使わん）  */
		}	ROOT;


/****************************/
/*  関数のプロトタイプ宣言  */
/****************************/

/*  普通に書庫アクセスするための関数  */
#ifdef __cplusplus
extern "C" {
#endif
extern int		islzh( char *filename );
extern int		open_root( char *lzh_filename , ROOT *root );
extern void		close_root( ROOT *root );
extern int		get_all_header( ROOT *root );
extern int		lzh_fopen( ROOT *root , int n );
extern int		lzh_fopen2( ROOT *root , char *filename );
extern int		lzh_fgetc( void );
extern int		lzh_fseek( unsigned long offset , int origin );
extern unsigned long lzh_fread( void *buffer , unsigned long byte );
extern unsigned long lzh_ftell( void );

/*  自分で書庫操作するための関数（よく理解した人だけ使ってね）  */
extern int		decode_initilizing( ROOT *root );
extern int		LZHHDR_alloc( ROOT *root );
extern void		LZHHDR_free( ROOT *root );
extern void		all_LZHHDR_free( ROOT *root );
extern int		header_analysis( ROOT *root );
extern LZHHDR	*get_LZHHDR( ROOT *root , int n );
extern LZHHDR	*get_LZHHDR2( ROOT *root , char *filename );

/*  デバック用関数  */
extern void lzh_display_status( void );

/*  その他  */
extern void set_malloc( void *(*malloc_function)() , void (*free_function)() );
#ifdef __cplusplus
}
#endif


/********************/
/*  各関数の使い方  */
/********************


■  int islzh( char *filename )

  機  能：指定するファイルが書庫を含んだファイルかどうかを検査する

  ﾊﾟﾗﾒｰﾀ：filename → チェックしたいファイル名

  戻り値：０.......  正常な書庫ファイル
		  １.......  書庫ファイルがみつからない
		  ２.......  指定ファイルは書庫ファイルでない

■  int	open_root( char *lzh_filename , ROOT *root )

  機  能：書庫ファイルのアクセス開始宣言

  ﾊﾟﾗﾒｰﾀ：lzh_filename → オープンする書庫ファイル名
		  root         → 書庫のルート情報を記録する変数のポインタ。
		                  (FILE *)みたいなもの。

  戻り値：０.......  エラーなし
		  １.......  指定ファイルが見つからない（オープンエラー）
		  ２.......  指定ファイルは書庫ファイルでない
		  			（'-lh5-'なんかの method が見つからない）

■  void close_root( ROOT *root )

  機  能：書庫ファイルのアクセス終了宣言

  ﾊﾟﾗﾒｰﾀ：root         → クローズする ROOT（open_root で使ったもの）

  戻り値：なし

■  int get_all_header( ROOT *root )

  機  能：書庫内の全ヘッダの解釈（ファイル一覧の取得／ルート情報の読み込み）
		  （open_root 直後に使った場合のハナシ。厳密な機能は、現在
		    のファイルポインタ以降の全ヘッダを取得するというもの）

  ﾊﾟﾗﾒｰﾀ：ターゲットとなる ROOT（open_root で使ったもの）

  戻り値：０.......  正常終了
		  １.......  ヘッダが壊れてる？？（予約）
		  ２.......  ファイル読み込みエラー
		  ３.......  （予約）
		  ４.......  メモリ不足

■  int lzh_fopen( ROOT *root , int n )

  機  能：root で示す書庫ファイルの、ｎ個目のファイルのアクセス宣言
		  （※ lzh_fclose はない。
		       次の lzh_fopen・close_rootまでこのオープンは有効）

  ﾊﾟﾗﾒｰﾀ：root         → 書庫のﾙｰﾄ情報を記録した変数のポインタ
		  n            → ｎ番目のファイルをオープンしたい

  戻り値：０.......  正常終了
          ０以外...  ルート中にそんなファイルはない
                     （もしくはファイル一覧の取得をしてない）

■  int	lzh_fopen2( ROOT *root , char *filename )

  機  能：root で示す書庫ファイルの、「filename」のファイルのアクセス宣言
		  （※ lzh_fclose はない。
		       次の lzh_fopen・close_rootまでこのオープンは有効）

  ﾊﾟﾗﾒｰﾀ：root         → 書庫のﾙｰﾄ情報を記録した変数のポインタ
		  filename     → 「filename」のファイルをアクセスしたい

  戻り値：０.......  正常終了
          ０以外...  ルート中にそんなファイルはない
                     （もしくはファイル一覧の取得をしてない）

■  int lzh_fgetc( void )

  機  能：LHACCESS版 fgetc関数

  ﾊﾟﾗﾒｰﾀ：なし

  戻り値：EOF......  ファイルの終わり
          それ以外...  受け取った文字データ

■  long lzh_fread( void *buffer , long byte )

  機  能：LHACCESS版 fread関数
          （fread とちょっとパラメータが違うので注意）

  ﾊﾟﾗﾒｰﾀ：buffer       →  ファイルを読み込むバッファの先頭ポインタ
		  byte         →  何バイトデータ取得するか

  戻り値：読み込んだ文字数（通常、byte と同じ値が返るが、途中で EOFを
							検出した場合はそれより小さい値となる）

■  int lzh_fseek( unsigned long offset , int origin )

  機  能：LHACCESS版 fseek関数
		  （fseek とちょっとパラメータが違うので注意）

  ﾊﾟﾗﾒｰﾀ：offset       →  頭から offset バイト目にシークさせたい
          origin       →  何を基準にシークするか(SEEK_SET,SEEK_CUR,SEEK_END)

  戻り値：０.......  正常終了
          ０以外...  シークエラー

■  unsigned long lzh_ftell( void )

  機  能：LHACCESS版 ftell関数（何バイト読み取ったか）

  ﾊﾟﾗﾒｰﾀ：なし

  戻り値：lzh_fopen してから、現在までに読み込んだバイト数

■  int decode_initilizing( ROOT *root )

  機  能：root.now で示す LZHHDR の書庫を展開する際の初期化

  ﾊﾟﾗﾒｰﾀ：root         →  open_root で確保した変数
          root.now     →  展開するファイルを示す LZHHDR型 のポインタ
						  （open_root 後に、get_all_header や header_analysis
						    で取得した LZHHDR を指定する）

  戻り値：０.......  正常
		  １.......  ファイルのシークエラー（open_root をしてないとか）
		  ２.......  未サポートの圧縮形式

■  int LZHHDR_alloc( ROOT *root )

  機  能：次の LZHHDR 領域を確保する

  ﾊﾟﾗﾒｰﾀ：root         →  LZHHDRを追加したい ROOT

  戻り値：４.......  メモリ不足で領域確保できなかった

■  void LZHHDR_free( ROOT *root )

  機  能：一番最後にリンクされている LZHHDR 領域を開放する

  ﾊﾟﾗﾒｰﾀ：root         →  LZHHDRを削除したい ROOT

  戻り値：なし

■  void all_LZHHDR_free( ROOT *root )

  機  能：root に登録されいる 全ての LZHHDR を開放する

  ﾊﾟﾗﾒｰﾀ：root         →  LZHHDRを削除したい ROOT

  戻り値：なし

■  int header_analysis( ROOT *root )

  機  能：現在のファイルポインタ（root.fp）にある書庫ヘッダを解析して
		  root.now の LZHHDR にセットする

  ﾊﾟﾗﾒｰﾀ：root         →  操作対象となる ROOT
		  root.now     →  書庫情報を格納したい LZHHDR ポインタ
		  root.fp      →  対象書庫のファイルポインタ（普通ライブラリ任せ）

  戻り値：０.......正常終了
		  １.......ヘッダが壊れてる??（予約）
		  ２.......ファイル読み込みエラー（ヘッダ解析中にEOFを検出した）
		  ３.......ヘッダの終了マークを検出した

■  LZHHDR *get_LZHHDR( ROOT *root , int n )

  機  能：root に登録されている n 番目の LZHHDRポインタを取得する

  ﾊﾟﾗﾒｰﾀ：root         →  対象となる ROOT
		  n            →  ｎ番目が知りたいぉ

  戻り値：NULL.....    ｎ番目なんてのはない
          それ以外...  ｎ番目の LZHHDR ポインタ

■  LZHHDR *get_LZHHDR2( ROOT *root , char *filename )

  機  能：root に登録されている 「filename」の LZHHDRポインタを取得する

  ﾊﾟﾗﾒｰﾀ：root         →  対象となる ROOT
		  filename     →  このファイル名の LZHHDR が知りたい

  戻り値：NULL.....    見つからなかった
          それ以外...  見つかった LZHHDR ポインタ

■  void set_malloc( void *(*malloc_function)() , void (*free_function)() )

  機  能：ユーザ malloc,free 関数を登録する

  ﾊﾟﾗﾒｰﾀ：malloc_function → ユーザ malloc 関数名
		  free_function   → ユーザ free 関数名

  戻り値：なし

  補  足：この関数を使う前（初期状態）は、システムの malloc,free が使われる。
          つまり、普通、この関数を使う必要は全くない。必要に迫られた時だけ、
          この関数を思い出して欲しい。

  使用例：set_malloc( TL_malloc , TL_free );
*/
#endif
