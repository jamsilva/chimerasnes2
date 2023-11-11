static void decode( void )
{
	static int i, j;
	int c;

	loc = 0;

	if( count >= origsize )
	{	EOF_FLAG = 1;
		return;
	}

	if( flag == 1 )
	{	flag = 0;
		goto cont;
	}

	while (count < origsize) {
		if( method == 10 || method == 0 )		/*  case of '-lh0-'  */
		{
			int remain = origsize - count;				/*  ÇœÇ®ÇÀÇ±í«â¡  */
			if ( remain > dicsiz )  remain = dicsiz;	/*  ÇœÇ®ÇÀÇ±í«â¡  */
			count += (loc = (ushort) fread( text , 1 , remain , infile ));
			return;										/* Å™ ÇœÇ®ÇÀÇ±ïœçX */
		}
#ifndef POWERC
		c = decode_set.decode_c();
#else
		ush_func = decode_set.decode_c;
		c = ush_func();
#endif
		if (c <= UCHAR_MAX) {
			text[loc++] = c;
			count++;
			if (loc == (unsigned long)dicsiz)
				break;
		} else {
			j = c - offset;

#ifndef POWERC
			i = (loc - decode_set.decode_p(loc) - 1) & dicsiz1;
#else
			ush_func = decode_set.decode_p;
			i = (loc - ush_func(loc) - 1) & dicsiz1;
#endif

cont:;		while( j-- )
			{	count++;
				c = text[(i++) & dicsiz1];
				text[loc++] = c;
				if (loc == (unsigned long)dicsiz) {
					flag = 1;
					return;
				}
			}
		}
	}
}
