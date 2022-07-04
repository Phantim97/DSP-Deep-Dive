void convolution(const double* sig_src, double* sig_dst, const double* imp_resp, const int sig_len, const int imp_len)
{
	for (int i = 0; i < sig_len; i++)
	{
		for (int j = 0; j < imp_len; j++)
		{
			sig_dst[i + j] +=  sig_src[i] * imp_resp[j];
		}
	}
}