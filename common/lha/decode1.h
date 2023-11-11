#define	POWERC			/*  Power-C V2.0.1J でコンパイルする場合に定義
								  （それ以外でも定義していて構わない）　*/


struct decode_option {
	ushort (*decode_c)();
	ushort (*decode_p)();
	void (*decode_start)();
};

#define	SFX_SIZE	2048		/*  自己解凍プログラムは 2K 以下  */
#define DIC_SIZE 8192
#define NC (UCHAR_MAX + MAXMATCH + 2 - THRESHOLD)
								/* alphabet = {0, 1, 2, ..., NC - 1} */
#define CBIT 9  /* $\lfloor \log_2 NC \rfloor + 1$ */
#define USHRT_BIT 16	/* (CHAR_BIT * sizeof(ushort)) */
#define MAX_DICBIT    16
#define MAX_DICSIZ (1U << MAX_DICBIT)
#define MATCHBIT   8    /* bits for MAXMATCH - THRESHOLD */
#define MAXMATCH 256    /* formerly F (not more than UCHAR_MAX + 1) */
#define THRESHOLD  3    /* choose optimal value */

#define N_CHAR      (256 + 60 - THRESHOLD + 1)
#define TREESIZE_C  (N_CHAR * 2)
#define TREESIZE_P  (128 * 2)
#define TREESIZE    (TREESIZE_C + TREESIZE_P)
#define ROOT_C      0
#define ROOT_P      TREESIZE_C
#define N1 286  /* alphabet size */
#define N2 (2 * N1 - 1)  /* # of nodes in Huffman tree */
#define EXTRABITS 8  /* >= log2(F-THRESHOLD+258-N1) */
#define BUFBITS  16  /* >= log2(MAXBUF) */
#define LENFIELD  4  /* bit size of length field for tree output */
#define NP (MAX_DICBIT + 1)
#define NP2 (NP * 2 - 1)
#define NPP (MAX_DICBIT + 1)
#define NT (USHRT_BIT + 3)
#define PBIT 4  /* smallest integer such that (1U << PBIT) > NPP */
#define TBIT 5  /* smallest integer such that (1U << TBIT) > NT */
#define NPT 0x80
#define MAGIC0 18
#define MAGIC5 19


static void *(*MALLOC)() = malloc;
static void (*FREE)() = free;

static FILE *infile;
static ushort bitbuf;
static uchar  subbitbuf, bitcount;
static unsigned int n_max;
static short child [TREESIZE],
			 parent[TREESIZE],
			 block [TREESIZE],
			 edge  [TREESIZE],
			 stock [TREESIZE],
			 node  [TREESIZE / 2];
static unsigned short freq[TREESIZE];
static unsigned short total_p;
static int avail, n1;
static int most_p, nn;
static unsigned long nextcount;
static unsigned int np;
static int pbit = 4;
static ushort left[2 * NC - 1], right[2 * NC - 1];
static uchar c_len[NC], pt_len[NPT], pt_code[NPT];
static ushort c_table[4096], pt_table[256];
static ushort blocksize;
static unsigned char text[MAX_DICSIZ];		/* 辞書バッファ */
static int EOF_FLAG;
static unsigned long count;
static unsigned char *pointer;
static unsigned long origsize;
static unsigned long read_count;
static unsigned short dicbit;
static unsigned short maxmatch;
//static unsigned short loc;
static unsigned long loc;
static int method;
static int offset,flag;
static int fget_status;

static struct decode_option decode_define[9] = {
	{decode_c_dyn, decode_p_st0, decode_start_fix},		/* lh1 */
	{decode_c_dyn, decode_p_dyn, decode_start_dyn},		/* lh2 */
	{decode_c_st0, decode_p_st0, decode_start_st0},		/* lh3 */
	{decode_c_st1, decode_p_st1, decode_start_st1},		/* lh4 */
	{decode_c_st1, decode_p_st1, decode_start_st1},		/* lh5 */
	{decode_c_st1, decode_p_st1, decode_start_st1},		/* lh6 */
	{decode_c_st1, decode_p_st1, decode_start_st1},		/* lh7 */
	{decode_c_lzs, decode_p_lzs, decode_start_lzs},		/* lzs */
	{decode_c_lz5, decode_p_lz5, decode_start_lz5}		/* lz5 */
};

static char methods[13][6] = {
	"-lh0-", "-lh1-", "-lh2-", "-lh3-", "-lh4-", 
	"-lh5-", "-lh6-", "-lh7-", "-lzs-", "-lz5-",
	"-lz4-", "-lhd-", "\0\0\0\0\0"
};

static int larc_flag, flagcnt, matchpos;

static int	dicsiz,dicsiz1;
static struct decode_option decode_set;

static ROOT *last_root;

static int fixed[2][16] = {
	{3, 0x01, 0x04, 0x0c, 0x18, 0x30, 0},				/* old compatible */
	{2, 0x01, 0x01, 0x03, 0x06, 0x0D, 0x1F, 0x4E, 0}	/* 8K buf */
};


#ifdef POWERC
static ushort (*ush_func)();
static void   (*voi_func)();
#endif
