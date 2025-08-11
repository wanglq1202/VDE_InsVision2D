#pragma once




struct ccInsImage {
	unsigned char * data;
	int width;
	int height;
	int stride;
	int channels;
};


struct ccInsPointi
{
	int x;
	int y;

	ccInsPointi() {
		x = 0;
		y = 0;
	}
	ccInsPointi(int x1,int y1) {
		x = x1;
		y = y1;
	}
};
