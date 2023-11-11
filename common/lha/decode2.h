typedef unsigned char  uchar;   /*  8 bits */
typedef unsigned int   uint;    /* 16 - 32 bits or more */
typedef unsigned short ushort;  /* 16 bits */
typedef unsigned long  ulong;   /* 32 bits or more */


/*  関数のプロトタイプ宣言(static function のみ)  */

/*  header.c  */
static unsigned char READBYTE( FILE *fp );
static unsigned short READWORD( FILE *fp );
static unsigned long READDWORD( FILE *fp );

/*  crcio.c  */
static void fillbuf(uchar n);
static ushort getbits(uchar n);
static void init_getbits(void);

/*  dhuf.c  */
static void start_c_dyn(void);
static void start_p_dyn(void);
static void decode_start_dyn(void);
static void reconst(int start, int end);
static int swap_inc(int p);
static void update_c(int p);
static void update_p(int p);
static void make_new_node(int p);
static ushort decode_c_dyn(void);
static ushort decode_p_dyn(void);

/*  shuf.c  */
static void decode_start_st0(void);
static void ready_made(int method);
static void read_tree_c(void);
static void read_tree_p(void);
static void decode_start_fix(void);
static ushort decode_c_st0(void);
static ushort decode_p_st0(void);

/*  huf.c  */
static void read_pt_len(short nn, short nbit, short i_special);
static void read_c_len(void);
static ushort decode_c_st1(void);
static ushort decode_p_st1(void);
static void decode_start_st1(void);

/*  maketbl.c  */
static void make_table(short nchar, uchar bitlen[],	short tablebits, ushort table[]);

/*  extract.c  */
static void decode( void );

/*  larc.c  */
static ushort decode_c_lzs(void);
static ushort decode_p_lzs(int loc);
static void decode_start_lzs(void);
static ushort decode_c_lz5(void);
static ushort decode_p_lz5(int loc);
static void decode_start_lz5(void);
