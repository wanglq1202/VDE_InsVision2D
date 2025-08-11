#include"pch.h"
#include "IPTwoImageTool.h"


//【0】
IPTwoImageTool::IPTwoImageTool() {
	this->ImageAAlignmentX = 0;
	this->ImageAAlignmentY = 0;
	this->ImageBAlignmentX = 0;
	this->ImageBAlignmentY = 0;
	//
	this->OverflowMode_Add = 0;
	this->OverflowMode_Subtract = 0;
	this->MinMaxOperation = 0;
}


//【1】
bool IPTwoImageTool::SetParameters_Add(IPTwoImageAddParameters params) {
	this->ImageAAlignmentX = params.ImageAAlignmentX;
	this->ImageAAlignmentY = params.ImageAAlignmentY;
	this->ImageBAlignmentX = params.ImageBAlignmentX;
	this->ImageBAlignmentY = params.ImageBAlignmentY;
	//
	this->OverflowMode_Add = params.OverflowMode;
	this->OpenMatch_Add = params.OpenMatch;
	return true;
}



bool IPTwoImageTool::IPTwoImageAddTool(const cv::Mat& image1, const cv::Mat& image2, cv::Mat& imageresult) {
	//[1]
	if (image1.type() != image2.type() || (image1.type() != CV_8UC1 && image1.type() != CV_16UC1)) {
		return false;
	}
	int imagetype;
	if (image1.type() == CV_8UC1) {
		imagetype = 0;
	}
	else {
		imagetype = 1;
	}
	//[2]如果无roi，定义maskrect为全图大小
	if (this->flagMask == 0) {
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect = cv::Rect(0, 0, image1.cols, image1.rows);

	}
	if (this->flagMask_Assist == 0) {
		this->offsetMaskCut_x_Assist = 0;
		this->offsetMaskCut_y_Assist = 0;
		this->maskrect_Assist = cv::Rect(0, 0, image2.cols, image2.rows);
	}
	//[4]计算小图的offset
	int startx_1 = this->maskrect.x;
	int starty_1 = this->maskrect.y;
	int endx_1 = this->maskrect.x + this->maskrect.width;
	int endy_1 = this->maskrect.y + this->maskrect.height;
	//
	int startx_2 = (int)this->maskrect_Assist.x;
	int starty_2 = (int)this->maskrect_Assist.y;
	int endx_2 = (int)(this->maskrect_Assist.x + this->maskrect_Assist.width);
	int endy_2 = (int)(this->maskrect_Assist.y + this->maskrect_Assist.height);


	int offsetx_A_B, offsety_A_B;
	if (this->OpenMatch_Add == 0) {
		offsetx_A_B = (startx_1 - startx_2);
		offsety_A_B = (starty_1 - starty_2);
	}
	else {
		offsetx_A_B = round(this->ImageAAlignmentX - this->ImageBAlignmentX);
		offsety_A_B = round(this->ImageAAlignmentY - this->ImageBAlignmentY);
	}


	//[5]开始执行图像相加
	int widthresult = min(endx_1, endx_2 + offsetx_A_B) - max(startx_1, startx_2 + offsetx_A_B);
	int heightresult = min(endy_1, endy_2 + offsety_A_B) - max(starty_1, starty_2 + offsety_A_B);


	//
	if (widthresult < 2 || heightresult < 2) {
		imageresult = cv::Mat(0, 0, image1.type());
		return false;
	}
	else {
		imageresult = cv::Mat(heightresult, widthresult, image1.type());
		//
		starty_1 = max(starty_1, starty_2 + offsety_A_B);
		endy_1 = min(endy_1, endy_2 + offsety_A_B);
		startx_1 = max(startx_1, startx_2 + offsetx_A_B);
		endx_1 = min(endx_1, endx_2 + offsetx_A_B);
		//
		if (imagetype == 0) {
			//8grey
			int r__ = 0;
			__m128i move1 = _mm_setr_epi8(0, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1);
			__m128i move2 = _mm_setr_epi8(0, 2, 4, 6, 8, 10, 12, 14, -1, -1, -1, -1, -1, -1, -1, -1);
			__m128i highs = _mm_set1_epi16(255);
			//
			for (int r = starty_1; r < endy_1; r++) {
				const uchar* image1data = image1.ptr<uchar>(r);
				const uchar* image2data = image2.ptr<uchar>(r - offsety_A_B) - offsetx_A_B;
				uchar* imageresultdata = imageresult.ptr<uchar>(r__);
				r__++;
				int c__ = 0;
				int c = startx_1;
				for (; c < endx_1-7; c+=8) {
					__m128i p1aL_input1 = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(image1data + c)), move1);
					__m128i p1aL_input2 = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(image2data + c)), move1);
					__m128i p1aL_result = _mm_add_epi16(p1aL_input1, p1aL_input2);
					if (this->OverflowMode_Add == 0) {
						__m128i result = _mm_shuffle_epi8(_mm_min_epi16(highs, p1aL_result), move2);
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), result);
					}
					else if (this->OverflowMode_Add == 1) {
						__m128i result0 = _mm_sub_epi16(p1aL_result, _mm_slli_epi16(_mm_srli_epi16(p1aL_result, 8), 8));
						__m128i result = _mm_shuffle_epi8(result0, move2);
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), result);
					}
					else {
						__m128i result = _mm_shuffle_epi8(_mm_srli_epi32(p1aL_result, 1), move2);
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), result);
					}
					c__+=8;
				}
				for (; c < endx_1; c++) {
					if (this->OverflowMode_Add == 0) {
						imageresultdata[c__] = min(255, image1data[c] + image2data[c]);
					}
					else if (this->OverflowMode_Add == 1) {
						imageresultdata[c__] = image1data[c] + image2data[c];
					}
					else {
						imageresultdata[c__] = (image1data[c] + image2data[c]) / 2;
					}
					c__++;

				}
			}
		}
		else {
			//16grey
			int r__ = 0;
			for (int r = starty_1; r < endy_1; r++) {
				const ushort* image1data = image1.ptr<ushort>(r);
				const ushort* image2data = image2.ptr<ushort>(r - offsety_A_B) - offsetx_A_B;
				ushort* imageresultdata = imageresult.ptr<ushort>(r__);
				r__++;
				int c__ = 0;
				for (int c = startx_1; c < endx_1; c++) {
					if (this->OverflowMode_Add == 0) {
						imageresultdata[c__] = min(65535, image1data[c] + image2data[c]);
					}
					else if (this->OverflowMode_Add == 1) {
						imageresultdata[c__] = image1data[c] + image2data[c];
					}
					else {
						imageresultdata[c__] = (image1data[c] + image2data[c]) / 2;
					}
					c__++;
				}
			}
		}
	}


	return true;
}





//【2】1:取大，2：取小
bool IPTwoImageTool::SetParameters_MinMax(IPTwoImageMinMaxParameters params) {
	this->ImageAAlignmentX = params.ImageAAlignmentX;
	this->ImageAAlignmentY = params.ImageAAlignmentY;
	this->ImageBAlignmentX = params.ImageBAlignmentX;
	this->ImageBAlignmentY = params.ImageBAlignmentY;
	//
	this->MinMaxOperation = params.MinMaxOperation;
	this->OpenMatch_MinMax = params.OpenMatch;

	return true;
}





bool IPTwoImageTool::IPTwoImageMinMaxTool(const  cv::Mat& image1, const  cv::Mat& image2, cv::Mat& imageresult) {
	//[1]
	if (image1.type() != image2.type() || (image1.type() != CV_8UC1 && image1.type() != CV_16UC1)) {
		return false;
	}
	int imagetype;
	if (image1.type() == CV_8UC1) {
		imagetype = 0;
	}
	else {
		imagetype = 1;
	}
	//[2]如果无roi，定义maskrect为全图大小
	if (this->flagMask == 0) {
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect = cv::Rect(0, 0, image1.cols, image1.rows);

	}
	if (this->flagMask_Assist == 0) {
		this->offsetMaskCut_x_Assist = 0;
		this->offsetMaskCut_y_Assist = 0;
		this->maskrect_Assist = cv::Rect(0, 0, image2.cols, image2.rows);
	}
	//[4]计算小图的offset
	int startx_1 = this->maskrect.x;
	int starty_1 = this->maskrect.y;
	int endx_1 = this->maskrect.x + this->maskrect.width;
	int endy_1 = this->maskrect.y + this->maskrect.height;
	//
	int startx_2 = (int)this->maskrect_Assist.x;
	int starty_2 = (int)this->maskrect_Assist.y;
	int endx_2 = (int)(this->maskrect_Assist.x + this->maskrect_Assist.width);
	int endy_2 = (int)(this->maskrect_Assist.y + this->maskrect_Assist.height);


	int offsetx_A_B, offsety_A_B;
	if (this->OpenMatch_MinMax == 0) {
		offsetx_A_B = (startx_1 - startx_2);
		offsety_A_B = (starty_1 - starty_2);
	}
	else {
		offsetx_A_B = round(this->ImageAAlignmentX - this->ImageBAlignmentX);
		offsety_A_B = round(this->ImageAAlignmentY - this->ImageBAlignmentY);
	}


	//[5]开始执行图像相减
	int widthresult = min(endx_1, endx_2 + offsetx_A_B) - max(startx_1, startx_2 + offsetx_A_B);
	int heightresult = min(endy_1, endy_2 + offsety_A_B) - max(starty_1, starty_2 + offsety_A_B);



	//
	if (widthresult < 2 ||
		heightresult < 2) {
		imageresult = cv::Mat(0, 0, image1.type());
		return false;
	}
	else {
		imageresult = cv::Mat(heightresult, widthresult, image1.type());
		//
		starty_1 = max(starty_1, starty_2 + offsety_A_B);
		endy_1 = min(endy_1, endy_2 + offsety_A_B);
		startx_1 = max(startx_1, startx_2 + offsetx_A_B);
		endx_1 = min(endx_1, endx_2 + offsetx_A_B);
		//
		if (imagetype == 0) {
			//8grey
			int r__ = 0;
			//
			for (int r = starty_1; r < endy_1; r++) {
				const uchar* image1data = image1.ptr<uchar>(r);
				const uchar* image2data = image2.ptr<uchar>(r - offsety_A_B) - offsetx_A_B;
				uchar* imageresultdata = imageresult.ptr<uchar>(r__);
				r__++;
				int c__ = 0;
				int c = startx_1;
				//avx
				//for (; c < endx_1 - 31; c += 32) {
				//	__m256i p1aL_input1 = _mm256_loadu_si256((__m256i *)(image1data + c));
				//	__m256i p1aL_input2 = _mm256_loadu_si256((__m256i *)(image2data + c));
				//	if (this->MinMaxOperation == 0) {
				//		_mm256_storeu_si256((__m256i *)(imageresultdata + c__), _mm256_min_epu8(p1aL_input1, p1aL_input2));
				//	}
				//	else {
				//		_mm256_storeu_si256((__m256i *)(imageresultdata + c__), _mm256_max_epu8(p1aL_input1, p1aL_input2));
				//	}
				//	c__ += 32;
				//}

				//sse
				for (; c < endx_1 - 15; c += 16) {
					__m128i p1aL_input1 = _mm_loadu_si128((__m128i *)(image1data + c));
					__m128i p1aL_input2 = _mm_loadu_si128((__m128i *)(image2data + c));

					if (this->MinMaxOperation == 0) {
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), _mm_min_epu8(p1aL_input1, p1aL_input2));
					}
					else {
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), _mm_max_epu8(p1aL_input1, p1aL_input2));
					}
					c__ += 16;
				}




				for (; c < endx_1; c++) {
					if (this->MinMaxOperation == 0) {
						imageresultdata[c__] = min(image1data[c], image2data[c]);
					}
					else {
						imageresultdata[c__] = max(image1data[c], image2data[c]);
					}
					c__++;

				}
			}
		}
		else {
			//16grey
			int r__ = 0;
			for (int r = starty_1; r < endy_1; r++) {
				const ushort* image1data = image1.ptr<ushort>(r);
				const ushort* image2data = image2.ptr<ushort>(r - offsety_A_B) - offsetx_A_B;
				ushort* imageresultdata = imageresult.ptr<ushort>(r__);
				r__++;
				int c__ = 0;
				for (int c = startx_1; c < endx_1; c++) {
					if (this->MinMaxOperation == 0) {
						imageresultdata[c__] = min(image1data[c], image2data[c]);
					}
					else {
						imageresultdata[c__] = max(image1data[c], image2data[c]);
					}
					c__++;

				}
			}
		}
	}

	return true;
}







//【3】
bool IPTwoImageTool::SetParameters_Subtract(IPTwoImageSubtractParameters params) {
	this->ImageAAlignmentX = params.ImageAAlignmentX;
	this->ImageAAlignmentY = params.ImageAAlignmentY;
	this->ImageBAlignmentX = params.ImageBAlignmentX;
	this->ImageBAlignmentY = params.ImageBAlignmentY;
	//
	this->OverflowMode_Subtract = params.OverflowMode;
	this->OpenMatch_Subtract = params.OpenMatch;

	return true;
}



bool IPTwoImageTool::IPTwoImageSubtractTool(const cv::Mat& image1, const  cv::Mat& image2, cv::Mat& imageresult) {
	//[1]
	if (image1.type() != image2.type() || (image1.type() != CV_8UC1 && image1.type() != CV_16UC1)) {
		return false;
	}
	int imagetype;
	if (image1.type() == CV_8UC1) {
		imagetype = 0;
	}
	else {
		imagetype = 1;
	}
	//[2]如果无roi，定义maskrect为全图大小
	if (this->flagMask == 0) {
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect = cv::Rect(0, 0, image1.cols, image1.rows);

	}
	if (this->flagMask_Assist == 0) {
		this->offsetMaskCut_x_Assist = 0;
		this->offsetMaskCut_y_Assist = 0;
		this->maskrect_Assist = cv::Rect(0, 0, image2.cols, image2.rows);
	}
	//[4]计算小图的offset
	int startx_1 = this->maskrect.x;
	int starty_1 = this->maskrect.y;
	int endx_1 = this->maskrect.x + this->maskrect.width;
	int endy_1 = this->maskrect.y + this->maskrect.height;
	//
	int startx_2 = (int)this->maskrect_Assist.x;
	int starty_2 = (int)this->maskrect_Assist.y;
	int endx_2 = (int)(this->maskrect_Assist.x + this->maskrect_Assist.width);
	int endy_2 = (int)(this->maskrect_Assist.y + this->maskrect_Assist.height);


	int offsetx_A_B, offsety_A_B;
	if (this->OpenMatch_Subtract == 0) {
		offsetx_A_B = (startx_1 - startx_2);
		offsety_A_B = (starty_1 - starty_2);
	}
	else {
		offsetx_A_B = round(this->ImageAAlignmentX - this->ImageBAlignmentX);
		offsety_A_B = round(this->ImageAAlignmentY - this->ImageBAlignmentY);
	}



	//[5]开始执行图像相减
	int widthresult = min(endx_1, endx_2 + offsetx_A_B) - max(startx_1, startx_2 + offsetx_A_B);
	int heightresult = min(endy_1, endy_2 + offsety_A_B) - max(starty_1, starty_2 + offsety_A_B);


	//
	if (widthresult < 2 ||
		heightresult < 2) {
		imageresult = cv::Mat(0, 0, image1.type());
		return false;
	}
	else {
		imageresult = cv::Mat(heightresult, widthresult, image1.type());
		//
		starty_1 = max(starty_1, starty_2 + offsety_A_B);
		endy_1 = min(endy_1, endy_2 + offsety_A_B);
		startx_1 = max(startx_1, startx_2 + offsetx_A_B);
		endx_1 = min(endx_1, endx_2 + offsetx_A_B);
		//
		if (imagetype == 0) {
			//8grey
			
			////【原始实现】
			//int r__ = 0;
			//for (int r = starty_1; r < endy_1; r++) {
			//	const uchar* image1data = image1.ptr<uchar>(r);
			//	const uchar* image2data = image2.ptr<uchar>(r - offsety_A_B) - offsetx_A_B;
			//	uchar* imageresultdata = imageresult.ptr<uchar>(r__);
			//	r__++;
			//	int c__ = 0;
			//	int c = startx_1; 
			//	//
			//	for (int c = startx_1; c < endx_1; c++) {
			//		if (this->OverflowMode_Subtract == 0) {
			//			imageresultdata[c__] = max(0, image1data[c] - image2data[c]);
			//		}
			//		else if (this->OverflowMode_Subtract == 1) {
			//			imageresultdata[c__] = image1data[c] - image2data[c];
			//		}
			//		else if (this->OverflowMode_Subtract == 2) {
			//			imageresultdata[c__] = (image1data[c] - image2data[c]) / 2;
			//		}
			//		else {
			//			imageresultdata[c__] = abs(image1data[c] - image2data[c]);
			//		}
			//		c__++;
			//	}
			//}


			//【加速实现】
			__m128i move1 = _mm_setr_epi8(0, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1);
			__m128i move2 = _mm_setr_epi8(0, 2, 4, 6, 8, 10, 12, 14, -1, -1, -1, -1, -1, -1, -1, -1);
			__m128i lows = _mm_set1_epi16(0);
			//
			int r__ = 0;
			for (int r = starty_1; r < endy_1; r++) {
				const uchar* image1data = image1.ptr<uchar>(r);
				const uchar* image2data = image2.ptr<uchar>(r - offsety_A_B) - offsetx_A_B;
				uchar* imageresultdata = imageresult.ptr<uchar>(r__);
				r__++;
				int c__ = 0;
				int c = startx_1;
				for (; c < endx_1 - 7; c += 8) {
					__m128i p1aL_input1 = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(image1data + c)), move1);
					__m128i p1aL_input2 = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(image2data + c)), move1);
					__m128i p1aL_result = _mm_sub_epi16(p1aL_input1, p1aL_input2);
					if (this->OverflowMode_Subtract == 0) {
						__m128i result = _mm_shuffle_epi8(_mm_max_epi16(lows, p1aL_result), move2);
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), result);
					}
					else if (this->OverflowMode_Subtract == 1) {
						__m128i result = _mm_shuffle_epi8(p1aL_result, move2);
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), result);
					}
					else  if (this->OverflowMode_Subtract == 2) {
						__m128i result = _mm_shuffle_epi8(_mm_srli_epi32(p1aL_result, 1), move2);
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), result);
					}
					else {
						__m128i result = _mm_shuffle_epi8(_mm_abs_epi16(p1aL_result), move2);
						_mm_storeu_si128((__m128i *)(imageresultdata + c__), result);
					}
					c__ += 8;
				}
				
				for (; c < endx_1; c++) {
					if (this->OverflowMode_Subtract == 0) {
						imageresultdata[c__] = max(0, image1data[c] - image2data[c]);
					}
					else if (this->OverflowMode_Subtract == 1) {
						imageresultdata[c__] = image1data[c] - image2data[c];
					}
					else if (this->OverflowMode_Subtract == 2) {
						imageresultdata[c__] = (image1data[c] - image2data[c]) / 2;
					}
					else {
						imageresultdata[c__] = abs(image1data[c] - image2data[c]);
					}
					c__++;
				}
			}


		}
		else {
			//16grey
			int r__ = 0;
			for (int r = starty_1; r < endy_1; r++) {
				const ushort* image1data = image1.ptr<ushort>(r);
				const ushort* image2data = image2.ptr<ushort>(r - offsety_A_B) - offsetx_A_B;
				ushort* imageresultdata = imageresult.ptr<ushort>(r__);
				r__++;
				int c__ = 0;
				for (int c = startx_1; c < endx_1; c++) {
					if (this->OverflowMode_Subtract == 0) {
						imageresultdata[c__] = max(0, image1data[c] - image2data[c]);
					}
					else if (this->OverflowMode_Subtract == 1) {
						imageresultdata[c__] = image1data[c] - image2data[c];
					}
					else if (this->OverflowMode_Subtract == 2) {
						imageresultdata[c__] = (image1data[c] - image2data[c]) / 2;
					}
					else {
						imageresultdata[c__] = abs(image1data[c] - image2data[c]);
					}
					c__++;

				}
			}
		}
	}

	return true;
}






























////【4】图像拼接1
////0:纵向拼接 1:横向拼接
//bool IPTwoImageTool::ImageStitchTool(const vector<cv::Mat>& images, Mat&imageResult, int flag) {
//	if (images.size() == 0) {
//		return false;
//	}
//	if (flag == 0) {
//		//纵向拼接，确认图像行数都相等
//		int rowsresult = 0;
//		for (int i = 0; i < images.size(); i++) {
//			if (images[i].cols != images[0].cols || images[i].type() != images[0].type()) {
//				return false;
//			}
//			rowsresult += images[i].rows;
//		}
//		//开始拼接
//		imageResult = cv::Mat::zeros(cv::Size(rowsresult, images[0].cols), images[0].type());
//		if (imageResult.channels() == 1) {
//			int r_result = 0;
//			for (int i = 0; i < images.size(); i++) {
//
//				for (int r = 0; r < images[i].rows; r++) {
//					for (int c = 0; c < images[i].cols; c++) {
//						imageResult.at<uchar>(r_result, c) = images[i].at<uchar>(r, c);
//					}
//					r_result++;
//				}
//			}
//			return true;
//		}
//		else if (imageResult.channels() == 3) {
//			int r_result = 0;
//			for (int i = 0; i < images.size(); i++) {
//				for (int r = 0; r < images[i].rows; r++) {
//					for (int c = 0; c < images[i].cols; c++) {
//						imageResult.at<Vec3b>(r_result, c)[0] = images[i].at<Vec3b>(r, c)[0];
//						imageResult.at<Vec3b>(r_result, c)[1] = images[i].at<Vec3b>(r, c)[1];
//						imageResult.at<Vec3b>(r_result, c)[2] = images[i].at<Vec3b>(r, c)[2];
//					}
//					r_result++;
//				}
//			}
//			return true;
//		}
//		else {
//			return false;
//		}
//		return true;
//	}
//	else {
//		//横向拼接，确认图像列数都相等
//		int colsresult = 0;
//		for (int i = 0; i < images.size(); i++) {
//			if (images[i].rows != images[0].rows || images[i].type() != images[0].type()) {
//				return false;
//			}
//			colsresult += images[i].cols;
//		}
//		//开始拼接
//		imageResult = cv::Mat::zeros(cv::Size(images[0].rows, colsresult), images[0].type());
//		if (imageResult.channels() == 1) {
//			int c_result = 0;
//			for (int i = 0; i < images.size(); i++) {
//				for (int r = 0; r < images[i].rows; r++) {
//					for (int c = 0; c < images[i].cols; c++) {
//						imageResult.at<uchar>(r, c_result + c) = images[i].at<uchar>(r, c);
//					}
//				}
//				c_result += images[i].cols;
//			}
//			return true;
//		}
//		else if (imageResult.channels() == 3) {
//			int c_result = 0;
//			for (int i = 0; i < images.size(); i++) {
//				for (int r = 0; r < images[i].rows; r++) {
//					for (int c = 0; c < images[i].cols; c++) {
//						imageResult.at<Vec3b>(r, c_result + c)[0] = images[i].at<Vec3b>(r, c)[0];
//						imageResult.at<Vec3b>(r, c_result + c)[1] = images[i].at<Vec3b>(r, c)[1];
//						imageResult.at<Vec3b>(r, c_result + c)[2] = images[i].at<Vec3b>(r, c)[2];
//					}
//				}
//				c_result += images[i].cols;
//			}
//			return true;
//		}
//		else {
//			return false;
//		}
//		return true;
//
//	}
//	return false;
//}
//
//
//
//
////【5】图像拼接2
////根据每个图像给出在大图中的坐标原点拼接
//bool IPTwoImageTool::ImageStitchTool(const vector<cv::Mat>& images, Mat&imageResult, vector<cv::Point> Origins) {
//	if (images.size() != Origins.size() || images.size() == 0) {
//		return false;
//	}
//	//计算结果图尺寸
//	int resultRow = 0;
//	int resultCol = 0;
//	for (int i = 0; i < images.size(); i++) {
//		if (images[i].type() != images[0].type()) {
//			return false;
//		}
//		if (images[i].rows + Origins[i].y > resultRow) {
//			resultRow = images[i].rows + Origins[i].y;
//		}
//		if (images[i].cols + Origins[i].x > resultCol) {
//			resultCol = images[i].cols + Origins[i].x;
//		}
//	}
//	//创建结果图
//	imageResult = cv::Mat::zeros(cv::Size(resultRow, resultCol), images[0].type());
//	//开始拼图
//	if (images[0].channels() == 1) {
//		for (int i = 0; i < images.size(); i++) {
//			for (int r = 0; r < images[i].rows; r++) {
//				for (int c = 0; c < images[i].cols; c++) {
//					imageResult.at<uchar>(r + Origins[i].y, c + Origins[i].x) = images[i].at<uchar>(r, c);
//				}
//			}
//		}
//		return true;
//	}
//	else if (images[0].channels() == 3) {
//		for (int i = 0; i < images.size(); i++) {
//			for (int r = 0; r < images[i].rows; r++) {
//				for (int c = 0; c < images[i].cols; c++) {
//					imageResult.at<Vec3b>(r + Origins[i].y, c + Origins[i].x)[0] = images[i].at<Vec3b>(r, c)[0];
//					imageResult.at<Vec3b>(r + Origins[i].y, c + Origins[i].x)[1] = images[i].at<Vec3b>(r, c)[1];
//					imageResult.at<Vec3b>(r + Origins[i].y, c + Origins[i].x)[2] = images[i].at<Vec3b>(r, c)[2];
//				}
//			}
//		}
//		return true;
//	}
//	else {
//		return false;
//	}
//
//	return true;
//}
//
