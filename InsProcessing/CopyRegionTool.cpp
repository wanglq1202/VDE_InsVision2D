#include"pch.h"
#include <mutex>
#include "CopyRegionTool.h"
//







//【2】模块2：遍历图像
//[2-1]8gray、拷贝图像




//void CopyRegionTool::grayimage_CopyRegion_128(Mat& imageinput, Mat& imagemask, Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
//	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {
//
//	__m128i outside = _mm_set_epi8(grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
//		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
//		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
//		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside); // 16个16位无符号整数
//
//	//[2023-06-28]
//	int imageinputstride = imageinput.step;
//	int imagemaskstride = imagemask.step;
//	int imageresultstride = imageresult.step;
//	uchar *imageinput_data = imageinput.data;
//	uchar *imagemask_data = imagemask.data;
//	uchar *imageresult_data = imageresult.data;
//	//
//	for (int i = r_start; i < r_end; ++i)
//	{
//		uchar *imageinput_data_r = imageinput_data + (maskoffset_y + i) * imageinputstride;
//		uchar *imagemask_data_r = imagemask_data + i * imagemaskstride;
//		uchar *imageresult_data_r = imageresult_data + (offset_y + maskoffset_y + i) * imageresultstride;
//
//
//		//每次处理16个像素
//		int j = c_start;
//		for (; j < c_end - 15; j += 16)
//		{
//			//[1]把字节数据读入并和相应的权重相乘
//			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + maskoffset_x + j));
//			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + j));
//
//			//
//			if (typeOutsideMask == 0) {
//				outside = _mm_loadu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j));
//			}
//			__m128i maskBits = _mm_cmpeq_epi8(p1aL_mask, zero_128_8);
//			__m128i p1aL_result1 = _mm_andnot_si128(maskBits, p1aL_input);
//			__m128i p1aL_result2 = _mm_and_si128(maskBits, outside);
//			__m128i p1aL_result = _mm_adds_epi8(p1aL_result1, p1aL_result2);
//			_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), p1aL_result);
//		}
//		//补齐处理图像剩余几列数据
//		for (; j < c_end; j += 1)
//		{
//			if (*(imagemask_data_r + j)) {
//				imageresult_data_r[offset_x + maskoffset_x + j] = imageinput_data_r[maskoffset_x + j];
//			}
//			else {
//				if (typeOutsideMask != 0) {
//					imageresult_data_r[offset_x + maskoffset_x + j] = grayvaloutside;
//				}
//
//			}
//
//		}
//	}
//}





//下面版本为稳定版本【2024.01.08】

void CopyRegionTool::grayimage_CopyRegion_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {

	__m128i outside = _mm_set_epi8(grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside); // 16个16位无符号整数
	__m128i outsidesrli = _mm_srli_epi16(outside, 8);

	//[2023-06-28]
	int imageinputstride = imageinput.step;
	int imagemaskstride = imagemask.step;
	int imageresultstride = imageresult.step;
	uchar *imageinput_data = imageinput.data;
	uchar *imagemask_data = imagemask.data;
	uchar *imageresult_data = imageresult.data;
	//
	for (int i = r_start; i < r_end; ++i)
	{
		uchar *imageinput_data_r = imageinput_data + (maskoffset_y + i) * imageinputstride;
		uchar *imagemask_data_r = imagemask_data + i * imagemaskstride;
		uchar *imageresult_data_r = imageresult_data + (offset_y + maskoffset_y + i) * imageresultstride;


		//每次处理16个像素
		int j = c_start;
		for (; j < c_end - 15; j += 16)
		{
			//[1]把字节数据读入并和相应的权重相乘
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + maskoffset_x + j));
			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + j));

			//
			if (_mm_testc_si128(_mm_adds_epi8(p1aL_mask, one_128_8), one_128_8) == true) {
				if (typeOutsideMask != 0) {
					_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), outside);
				}
				else {
					outside = _mm_loadu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j));
					_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), outside);
				}
			}
			else if (_mm_testc_si128(p1aL_mask, one_128_8) == true) {
				_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), p1aL_input);
			}
			else {
				//p1aL_mask为0时,对应位置为grayvaloutside
				__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_mask);
				__m128i p1aL_outside;
				if (typeOutsideMask != 0) {
					__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
					__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
					p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
				}
				else {
					outside = _mm_loadu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j));
					__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
					__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), _mm_srli_epi16(outside, 8)), multiparam_lo_hi_128_8);
					p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
				}
				//
				__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_input, p1aL_mask), multiparam_lo_128_8);
				__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_input, 8), _mm_srli_epi16(p1aL_mask, 8)), multiparam_lo_hi_128_8);
				__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
				_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), p1aL_result);
			}
		}
		//补齐处理图像剩余几列数据
		for (; j < c_end; j += 1)
		{
			if (*(imagemask_data_r + j)) {
				imageresult_data_r[offset_x + maskoffset_x + j] = imageinput_data_r[maskoffset_x + j];
			}
			else {
				if (typeOutsideMask != 0) {
					imageresult_data_r[offset_x + maskoffset_x + j] = grayvaloutside;
				}
				else {
					//*(imageresult_data_r + offset_x + maskoffset_x + j) = *(imageresult_data_r + offset_x + maskoffset_x + j);
				}

			}

		}
	}
}









void CopyRegionTool::grayimage_CopyRegion(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {

	////【未加速版】
	for (int r = r_start; r < r_end; r++) {
		uchar* imageresultData = imageresult.ptr<uchar>(r + offset_y + maskoffset_y);
		uchar* imagemaskData = imagemask.ptr<uchar>(r);
		for (int c = c_start; c < c_end; c++) {
			if (imagemaskData[c] > 0) {
				if (r + maskoffset_y >= 0 &&
					r + maskoffset_y < imageinput.rows &&
					c + maskoffset_x >= 0 &&
					c + maskoffset_x < imageinput.cols) {
					imageresultData[c + offset_x + maskoffset_x] = imageinput.at<uchar>(r + maskoffset_y, c + maskoffset_x);
					continue;
				}
				else {
					if (typeOutsideMask != 0) {
						imageresultData[c + offset_x + maskoffset_x] = grayvaloutside;
						continue;
					}
				}
			}
			else if (typeOutsideMask != 0) {
				//如果点在外接矩形内
				imageresultData[c + offset_x + maskoffset_x] = grayvaloutside;
				continue;
			}
		}
	}
}



//[2-2]16gray、拷贝图像




void CopyRegionTool::grayimage_CopyRegion_16gray_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {

	__m128i outside = _mm_set_epi16(grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside); //8个16位整数
 
	////[2023-06-28]
	int width = imagemask.cols;
	int height = imagemask.rows;
	__m128i one_128_8_maskmove = _mm_shuffle_epi8(one_128_8, maskmove_128);
	//
	for (int i = r_start; i < r_end; ++i)
	{
		ushort *imageinput_data_r = imageinput.ptr<ushort>(maskoffset_y + i);
		unsigned char *imagemask_data_r = imagemask.ptr<unsigned char>(i);
		ushort *imageresult_data_r = imageresult.ptr<ushort>(offset_y + maskoffset_y + i);
		//每次处理8个像素
		int j;
		for (j = c_start; j < c_end - 7; j += 8)
		{
			//[1]把字节数据读入并和相应的权重相乘
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + maskoffset_x + j));
			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + j));
			p1aL_mask = _mm_shuffle_epi8(p1aL_mask, maskmove_128);
			//[2023.06.28]
			if (_mm_testc_si128(p1aL_mask, one_128_8_maskmove) == true) {
				_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), p1aL_input);
			}
			else {
				//p1aL_mask为0时,对应位置为grayvaloutside
				__m128i p1aL_outside_flag = _mm_sub_epi16(one_128_16, p1aL_mask);
				__m128i p1aL_outside;
				if (typeOutsideMask != 0) {
					p1aL_outside = _mm_mullo_epi16(p1aL_outside_flag, outside);

				}
				else {
					outside = _mm_loadu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j));
					p1aL_outside = _mm_mullo_epi16(p1aL_outside_flag, outside);
				}
				//
				__m128i p1aL_result = _mm_adds_epi16(p1aL_outside, _mm_mullo_epi16(p1aL_input, p1aL_mask));   //原始版本调用_mm_blendv_epi8
				_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), p1aL_result);
			}
		}
		//补齐处理图像剩余几列数据
		for (; j < c_end; j += 1)
		{
			if (*(imagemask_data_r + j)) {
				imageresult_data_r[offset_x + maskoffset_x + j] = imageinput_data_r[maskoffset_x + j];
				/**(imageresult_data_r + offset_x + maskoffset_x + j) = *(imageinput_data_r + maskoffset_x + j);*/
			}
			else {
				if (typeOutsideMask != 0) {
					imageresult_data_r[offset_x + maskoffset_x + j] = grayvaloutside;
					/**(imageresult_data_r + offset_x + maskoffset_x + j) = grayvaloutside;*/
				}
				else {
					//*(imageresult_data_r + offset_x + maskoffset_x + j) = *(imageresult_data_r + offset_x + maskoffset_x + j);
				}
			}
		}
	}


}




void CopyRegionTool::grayimage_CopyRegion_16gray(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {

	////【未加速版】
	for (int r = r_start; r < r_end; r++) {
		ushort* imageresultData = imageresult.ptr<ushort>(r + offset_y + maskoffset_y);
		uchar* imagemaskData = imagemask.ptr<uchar>(r);
		for (int c = c_start; c < c_end; c++) {
			if (imagemaskData[c] > 0) {
				if (r + maskoffset_y >= 0 &&
					r + maskoffset_y < imageinput.rows &&
					c + maskoffset_x >= 0 &&
					c + maskoffset_x < imageinput.cols) {
					imageresultData[c + offset_x + maskoffset_x] = imageinput.at<ushort>(r + maskoffset_y, c + maskoffset_x);
					continue;
				}
				else {
					if (typeOutsideMask != 0) {
						imageresultData[c + offset_x + maskoffset_x] = grayvaloutside;
						continue;
					}
				}
			}
			else if (typeOutsideMask != 0) {
				//如果点在外接矩形内
				imageresultData[c + offset_x + maskoffset_x] = grayvaloutside;
				continue;
			}
		}
	}
}


//[2-3]color、拷贝图像


void CopyRegionTool::colorimage_CopyRegion_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, cv::Scalar coloroutside, int r_start, int r_end, int c_start, int c_end) {
	//【加速测试版】
	//unsigned char *imageinput_data = imageinput.data;
	//unsigned char *imagemask_data = imagemask.data;
	//unsigned char *imageresult_data = imageresult.data;
	//
	if (typeOutsideMask == 0) {
		coloroutside = cv::Scalar(0,0,0);
	}
	//用于给mask外像素赋值的color值
	uint8_t coloroutside_0 = static_cast<uint8_t>(coloroutside[0]);
	uint8_t coloroutside_1 = static_cast<uint8_t>(coloroutside[1]);
	uint8_t coloroutside_2 = static_cast<uint8_t>(coloroutside[2]);

	__m128i outside = _mm_set_epi8(coloroutside_0, 
		coloroutside_2, coloroutside_1, coloroutside_0
		, coloroutside_2, coloroutside_1, coloroutside_0
		, coloroutside_2, coloroutside_1, coloroutside_0
		, coloroutside_2, coloroutside_1, coloroutside_0
		, coloroutside_2, coloroutside_1, coloroutside_0); // 16个8位无符号整数
	__m128i outsidesrli = _mm_srli_epi16(outside, 8);
	//__m128i one_128_8 = _mm_set_epi8(1, 1, 1, 1,
	//	1, 1, 1, 1,
	//	1, 1, 1, 1,
	//	1, 1, 1, 1); // 16个16位无符号整数

	//__m128i multiparam_lo_128_8 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	//__m128i multiparam_lo_hi_128_8 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	for (int i = r_start; i < r_end; ++i)
	{
		//unsigned char *imageinput_data_r = imageinput_data + (maskoffset_y + i) * imageinput.cols*3;
		//unsigned char *imagemask_data_r = imagemask_data + i * imagemask.cols;
		//unsigned char *imageresult_data_r = imageresult_data + (offset_y + maskoffset_y + i) * imageresult.cols*3;

		unsigned char *imageinput_data_r = imageinput.ptr<unsigned char>(maskoffset_y + i);
		unsigned char *imagemask_data_r = imagemask.ptr<unsigned char>(i);
		unsigned char *imageresult_data_r = imageresult.ptr<unsigned char>(offset_y + maskoffset_y + i);

		//每次处理5个像素
		int j;
		for (j = c_start; j < c_end - 4; j += 5)
		{
			//[1]把字节数据读入并和相应的权重相乘
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + (j + maskoffset_x)*3));
			//[1-1]读入mask，每个值要重复三次覆盖bgr三个通道
			uint8_t m[16] = { *(imagemask_data_r + j),*(imagemask_data_r + j), *(imagemask_data_r + j),
							   *(imagemask_data_r + j + 1),*(imagemask_data_r + j + 1), *(imagemask_data_r + j + 1),
							   *(imagemask_data_r + j + 2),*(imagemask_data_r + j + 2), *(imagemask_data_r + j + 2),
							   *(imagemask_data_r + j + 3),*(imagemask_data_r + j + 3), *(imagemask_data_r + j + 3),
							   *(imagemask_data_r + j + 4),*(imagemask_data_r + j + 4), *(imagemask_data_r + j + 4),
							   0 };
			__m128i p1aL_mask = _mm_loadu_si128((__m128i const*) m);
			//[1-2]创建一个p1aL_mask为0处值为grayvaloutside,其他位置值为0的__m128i
			//用于最后add在copyregion结果上
			__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_mask);
			__m128i p1aL_outside;
			if (typeOutsideMask != 0) {
				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
			    p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
			}
			else {
				outside = _mm_loadu_si128((__m128i *)(imageresult_data_r +   (j + offset_x + maskoffset_x)  * 3));
				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), _mm_srli_epi16(outside, 8)), multiparam_lo_hi_128_8);
				p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
			}
			//[1-3]执行mask为1时的copyregion
			__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_input, p1aL_mask), multiparam_lo_128_8);
			__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_input, 8), _mm_srli_epi16(p1aL_mask, 8)), multiparam_lo_hi_128_8);
			//[1-4]叠加mask为0的结果和mask为1的结果
			__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
			_mm_storeu_si128((__m128i *)(imageresult_data_r + (j + offset_x + maskoffset_x )*3), p1aL_result);
		}
		//补齐处理图像剩余几列数据
		for (; j < c_end; j++)
		{
			if (*(imagemask_data_r + j)) {
				*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3) = *(imageinput_data_r + (j + maskoffset_x) * 3);
				*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 1) = *(imageinput_data_r + (j + maskoffset_x) * 3 + 1 );
				*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 2) = *(imageinput_data_r + (j + maskoffset_x) * 3 + 2);
			}
			else {
				if (typeOutsideMask != 0) {
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3) = coloroutside[0];
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 1) = coloroutside[1];
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 2) = coloroutside[2];
				}
				else {
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3) = *(imageresult_data_r + (j + offset_x + maskoffset_x) * 3);
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 1) = *(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 1);
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 2) = *(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 2);
				}
			}
		}
	}


}



void CopyRegionTool::colorimage_CopyRegion(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, cv::Scalar coloroutside, int r_start, int r_end, int c_start, int c_end) {

	//【未加速版】
	for (int r = r_start; r < r_end; r++) {
		cv::Vec3b* imageresultData = imageresult.ptr<cv::Vec3b>(r + offset_y + maskoffset_y);
		uchar* imagemaskData = imagemask.ptr<uchar>(r);
		for (int c = c_start; c < c_end; c++) {
			if (imagemaskData[c] > 0) {
				if (r + maskoffset_y >= 0 &&
					r + maskoffset_y < imageinput.rows &&
					c + maskoffset_x >= 0 &&
					c + maskoffset_x < imageinput.cols) {
					imageresultData[c + offset_x + maskoffset_x] = imageinput.at<cv::Vec3b>(r + maskoffset_y, c + maskoffset_x);
					continue;
				}
				else {
					if (typeOutsideMask != 0) {
						imageresultData[c + offset_x + maskoffset_x][0] = coloroutside[0];
						imageresultData[c + offset_x + maskoffset_x][1] = coloroutside[1];
						imageresultData[c + offset_x + maskoffset_x][2] = coloroutside[2];
						continue;
					}
				}
			}
			else if (typeOutsideMask != 0) {
				//如果点在外接矩形内
				imageresultData[c + offset_x + maskoffset_x][0] = coloroutside[0];
				imageresultData[c + offset_x + maskoffset_x][1] = coloroutside[1];
				imageresultData[c + offset_x + maskoffset_x][2] = coloroutside[2];
				continue;
			}
		}
	}
}

//[2-4]8gray、指定灰度


void CopyRegionTool::grayval_CopyRegion_128(int gray, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {
	//【加速测试版】
	unsigned char *imagemask_data = imagemask.data;
	unsigned char *imageresult_data = imageresult.data;
	//
	if (typeOutsideMask == 0) {
		grayvaloutside = 0;
	}
	__m128i outside = _mm_set_epi8(grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside); // 16个16位无符号整数
	__m128i outsidesrli = _mm_srli_epi16(outside, 8);

	//__m128i one_128_8 = _mm_set_epi8(1, 1, 1, 1,1, 1, 1, 1,
	//	1, 1, 1, 1,1, 1, 1, 1); // 16个16位无符号整数

	//__m128i multiparam_lo_128_8 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	//__m128i multiparam_lo_hi_128_8 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	for (int i = r_start; i < r_end; ++i)
	{
		//unsigned char *imagemask_data_r = imagemask_data + i * imagemask.cols;
		//unsigned char *imageresult_data_r = imageresult_data + (offset_y + maskoffset_y + i) * imageresult.cols;
		unsigned char *imagemask_data_r = imagemask_data + i * imagemask.step;
		unsigned char *imageresult_data_r = imageresult_data + (offset_y + maskoffset_y + i) * imageresult.step;

		//每次处理16个像素
		int j;
		for (j = c_start; j < c_end - 15; j += 16)
		{
			//[1]把字节数据读入并和相应的权重相乘
			__m128i p1aL_input = _mm_set_epi8(gray, gray, gray, gray, gray, gray, gray, gray,
				gray, gray, gray, gray, gray, gray, gray, gray); // 16个16位无符号整数
			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + j));
			//p1aL_mask为0时,对应位置为grayvaloutside
			__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_mask);
			__m128i p1aL_outside;
			if (typeOutsideMask != 0) {
				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
				p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
			}
			else {
				outside = _mm_loadu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j));
				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), _mm_srli_epi16(outside, 8)), multiparam_lo_hi_128_8);
				p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
			}
			//
			__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_input, p1aL_mask), multiparam_lo_128_8);
			__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_input, 8), _mm_srli_epi16(p1aL_mask, 8)), multiparam_lo_hi_128_8);
			__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
			_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), p1aL_result);
		}
	
		//补齐处理图像剩余几列数据
		for (; j < c_end; j += 1)
		{
			if (*(imagemask_data_r + j)) {
				*(imageresult_data_r + offset_x + maskoffset_x + j) = gray;
			}
			else {
				if (typeOutsideMask != 0) {
					imageresult_data_r[offset_x + maskoffset_x + j] = grayvaloutside;
				}
				//*(imageresult_data_r + offset_x + maskoffset_x + j) = grayvaloutside;
			}

		}
	}


}



void CopyRegionTool::grayval_CopyRegion(int gray, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {

	////【未加速版】
	for (int r = r_start; r < r_end; r++) {
		uchar* imageresultData = imageresult.ptr<uchar>(r + offset_y + maskoffset_y);
		uchar* imagemaskData = imagemask.ptr<uchar>(r);
		for (int c = c_start; c < c_end; c++) {
			if (imagemaskData[c] > 0) {
				imageresultData[c + offset_x + maskoffset_x] = gray;
				continue;
			}
			else if (typeOutsideMask != 0) {
				//如果点在外接矩形内
				imageresultData[c + offset_x + maskoffset_x] = grayvaloutside;
				continue;
			}
		}
	}
}



//[2-5]16gray、指定灰度


void CopyRegionTool::grayval_CopyRegion_16gray_128(int gray, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {
	////【加速版】
	//unsigned char *imagemask_data = imagemask.data;
	//ushort *imageresult_data = imageresult.ptr<ushort>(0, 0);
	//
	if (typeOutsideMask == 0) {
		grayvaloutside = 0;
	}
	__m128i outside = _mm_set_epi16(grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside,
		grayvaloutside, grayvaloutside, grayvaloutside, grayvaloutside); //8个16位整数
	//__m128i one_128_16 = _mm_set_epi16(1, 1, 1, 1, 1, 1, 1, 1); // 8个16位整数
	//__m128i masksetr_128_16 = _mm_setr_epi8(0, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1);
	for (int i = r_start; i < r_end; ++i)
	{
		//unsigned char *imagemask_data_r = imagemask_data + i * imagemask.cols;
		//ushort *imageresult_data_r = imageresult_data + (offset_y + maskoffset_y + i) * imageresult.cols;
		//unsigned char *imagemask_data_r = imagemask_data + i * imagemask.step;
		//ushort *imageresult_data_r = imageresult_data + (offset_y + maskoffset_y + i) * imageresult.step / 2;

		unsigned char *imagemask_data_r = imagemask.ptr<unsigned char>(i);
		ushort *imageresult_data_r = imageresult.ptr<ushort>(offset_y + maskoffset_y + i);

		
		//每次处理16个像素
		int j;
		for (j = c_start; j < c_end - 7; j += 8)
		{
			//[1]把字节数据读入并和相应的权重相乘
			__m128i p1aL_input = _mm_set_epi16(gray, gray, gray, gray, gray, gray, gray, gray); // 8个16位整数
			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + j));
			p1aL_mask = _mm_shuffle_epi8(p1aL_mask, maskmove_128);
			//p1aL_mask为0时,对应位置为grayvaloutside
			__m128i p1aL_outside_flag = _mm_sub_epi16(one_128_16, p1aL_mask);
			__m128i p1aL_outside;
			if (typeOutsideMask != 0) {
				p1aL_outside = _mm_mullo_epi16(p1aL_outside_flag, outside);

			}
			else {
				outside = _mm_loadu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j));
				p1aL_outside = _mm_mullo_epi16(p1aL_outside_flag, outside);
			}
			//
			__m128i p1aL_result = _mm_adds_epi16(p1aL_outside, _mm_mullo_epi16(p1aL_input, p1aL_mask));   //原始版本调用_mm_blendv_epi8
			_mm_storeu_si128((__m128i *)(imageresult_data_r + offset_x + maskoffset_x + j), p1aL_result);

		}
		//补齐处理图像剩余几列数据
		for (; j < c_end; j += 1)
		{
			if (*(imagemask_data_r + j)) {
				*(imageresult_data_r + offset_x + maskoffset_x + j) = gray;
			}
			else {
				if (typeOutsideMask != 0) {
					imageresult_data_r[offset_x + maskoffset_x + j] = grayvaloutside;
				}
				//*(imageresult_data_r + offset_x + maskoffset_x + j) = grayvaloutside;
			}
		}
	}


}




void CopyRegionTool::grayval_CopyRegion_16gray(int gray, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end) {

	////【未加速版】
	for (int r = r_start; r < r_end; r++) {
		ushort* imageresultData = imageresult.ptr<ushort>(r + offset_y + maskoffset_y);
		uchar* imagemaskData = imagemask.ptr<uchar>(r);
		for (int c = c_start; c < c_end; c++) {
			if (imagemaskData[c] > 0) {
				imageresultData[c + offset_x + maskoffset_x] = gray;
				continue;
			}
			else if (typeOutsideMask != 0) {
				//如果点在外接矩形内
				imageresultData[c + offset_x + maskoffset_x] = grayvaloutside;
				continue;
			}
		}
	}
}


//[2-6]color、指定灰度



void CopyRegionTool::color_CopyRegion_128(cv::Scalar color, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, cv::Scalar coloroutside, int r_start, int r_end, int c_start, int c_end) {
	//【加速测试版】
	//unsigned char *imagemask_data = imagemask.data;
	//unsigned char *imageresult_data = imageresult.data;
	//
	if (typeOutsideMask == 0) {
		coloroutside = cv::Scalar(0, 0, 0);
	}
	//用于给mask外像素赋值的color值
	uint8_t coloroutside_0 = static_cast<uint8_t>(coloroutside[0]);
	uint8_t coloroutside_1 = static_cast<uint8_t>(coloroutside[1]);
	uint8_t coloroutside_2 = static_cast<uint8_t>(coloroutside[2]);

	__m128i outside = _mm_set_epi8(coloroutside_0,
		coloroutside_2, coloroutside_1, coloroutside_0
		, coloroutside_2, coloroutside_1, coloroutside_0
		, coloroutside_2, coloroutside_1, coloroutside_0
		, coloroutside_2, coloroutside_1, coloroutside_0
		, coloroutside_2, coloroutside_1, coloroutside_0); // 16个8位无符号整数
	__m128i outsidesrli = _mm_srli_epi16(outside, 8);

	//__m128i one_128_8 = _mm_set_epi8(1, 1, 1, 1,
	//	1, 1, 1, 1,
	//	1, 1, 1, 1,
	//	1, 1, 1, 1); // 16个16位无符号整数

	//__m128i multiparam_lo_128_8 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	//__m128i multiparam_lo_hi_128_8 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	for (int i = r_start; i < r_end; ++i)
	{
		//unsigned char *imagemask_data_r = imagemask_data + i * imagemask.cols;
		//unsigned char *imageresult_data_r = imageresult_data + (offset_y + maskoffset_y + i) * imageresult.cols * 3;
		unsigned char *imagemask_data_r = imagemask.ptr<unsigned char>(i);
		unsigned char *imageresult_data_r = imageresult.ptr<unsigned char>(offset_y + maskoffset_y + i);

		//每次处理5个像素
		int j;
		for (j = c_start; j < c_end - 4; j += 5)
		{
			//[1]把字节数据读入并和相应的权重相乘
			__m128i p1aL_input = _mm_set_epi8(color[0], color[2], color[1],
				                              color[0], color[2], color[1], 
				                              color[0], color[2], color[1],
				                              color[0], color[2], color[1], 
				                              color[0], color[2], color[1], color[0] ); // 16个16位无符号整数
			//[1-1]读入mask，每个值要重复三次覆盖bgr三个通道

			//[1-1]读入mask，每个值要重复三次覆盖bgr三个通道
			uint8_t m[16] = { *(imagemask_data_r + j),*(imagemask_data_r + j), *(imagemask_data_r + j),
							   *(imagemask_data_r + j + 1),*(imagemask_data_r + j + 1), *(imagemask_data_r + j + 1),
							   *(imagemask_data_r + j + 2),*(imagemask_data_r + j + 2), *(imagemask_data_r + j + 2),
							   *(imagemask_data_r + j + 3),*(imagemask_data_r + j + 3), *(imagemask_data_r + j + 3),
							   *(imagemask_data_r + j + 4),*(imagemask_data_r + j + 4), *(imagemask_data_r + j + 4),
							   0 };
			__m128i p1aL_mask = _mm_loadu_si128((__m128i const*) m);
			//[1-2]创建一个p1aL_mask为0处值为grayvaloutside,其他位置值为0的__m128i
			//用于最后add在copyregion结果上
			__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_mask);
			__m128i p1aL_outside;
			if (typeOutsideMask != 0) {
				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
				p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
			}
			else {
				outside = _mm_loadu_si128((__m128i *)(imageresult_data_r + (j + offset_x + maskoffset_x) * 3));
				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), _mm_srli_epi16(outside, 8)), multiparam_lo_hi_128_8);
				p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
			}
			//[1-3]执行mask为1时的copyregion
			__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_input, p1aL_mask), multiparam_lo_128_8);
			__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_input, 8), _mm_srli_epi16(p1aL_mask, 8)), multiparam_lo_hi_128_8);
			//[1-4]叠加mask为0的结果和mask为1的结果
			__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
			_mm_storeu_si128((__m128i *)(imageresult_data_r + (j + offset_x + maskoffset_x) * 3), p1aL_result);
		}
		//补齐处理图像剩余几列数据
		for (; j < c_end; j++)
		{
			if (*(imagemask_data_r + j)) {
				*(imageresult_data_r + (offset_x + maskoffset_x + j) * 3) = color[0];
				*(imageresult_data_r + (offset_x + maskoffset_x + j) * 3 + 1) = color[1];
				*(imageresult_data_r + (offset_x + maskoffset_x + j) * 3 + 2) = color[2];
			}
			else {
				if (typeOutsideMask != 0) {
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3) = coloroutside[0];
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 1) = coloroutside[1];
					*(imageresult_data_r + (j + offset_x + maskoffset_x) * 3 + 2) = coloroutside[2];
				}
			}
		}
	}



}


void CopyRegionTool::color_CopyRegion(cv::Scalar color, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
	int typeOutsideMask, cv::Scalar coloroutside, int r_start, int r_end, int c_start, int c_end) {

	//【2】未加速版本
	for (int r = r_start; r < r_end; r++) {
		cv::Vec3b* imageresultData = imageresult.ptr<cv::Vec3b>(r + offset_y + maskoffset_y);
		uchar* imagemaskData = imagemask.ptr<uchar>(r);
		for (int c = c_start; c < c_end; c++) {
			if (imagemaskData[c] > 0) {
				imageresultData[c + offset_x + maskoffset_x][0] = color[0];
				imageresultData[c + offset_x + maskoffset_x][1] = color[1];
				imageresultData[c + offset_x + maskoffset_x][2] = color[2];
				continue;
			}
			else if (typeOutsideMask != 0) {
				//如果点在外接矩形内
				imageresultData[c + offset_x + maskoffset_x][0] = coloroutside[0];
				imageresultData[c + offset_x + maskoffset_x][1] = coloroutside[1];
				imageresultData[c + offset_x + maskoffset_x][2] = coloroutside[2];
				continue;
			}
		}
	}
}







///////////////////////////////////////////////////////////////////////////【1】输入目标图像
///////////////////////////////////////////////////////////////////////////【1-1】Polygon
//【1】复制一张灰度图的一部分到另一张灰度图上
bool CopyRegionTool::RunCopyRegion(cv::Mat& imageinput, cv::Mat& imagedestination,
	int typeOutsideMask, int grayvaloutside, double offset_x, double offset_y) {
	if (imageinput.channels() != imagedestination.channels() ||
		imageinput.type() != imagedestination.type() ||
		imageinput.channels() != 1) {
		return false;
	}
	//[1]
	double start1 = static_cast<double>(cv::getTickCount());

	

	//
	int ioffset_x = (int)round(offset_x);
	int ioffset_y = (int)round(offset_y);
	//[2]
	int r_start, r_end, c_start, c_end;
	if (this->flagMask == 0) {
		//无roi
		r_start = -min(ioffset_y , 0);
		r_end = max(0, min(ioffset_y + imageinput.rows, imagedestination.rows) - ioffset_y);
		c_start = -min(ioffset_x, 0);
		c_end = max(0, min(ioffset_x+ imageinput.cols, imagedestination.cols) -ioffset_x);
		//
		cv::Rect r = cv::Rect(c_start, r_start, c_end - c_start, r_end - r_start);
		if (r.width>0 && r.height>0) {
			imageinput(r).copyTo(imagedestination(cv::Rect(r.x + ioffset_x, r.y + ioffset_y, r.width, r.height)));
		}
	}
	else {
		//有roi
		 r_start = -min(ioffset_y + this->offsetMaskCut_y, 0);
		 r_end = max(0, min(ioffset_y + this->offsetMaskCut_y + (int)this->maskrect.height, imagedestination.rows) - ioffset_y - this->offsetMaskCut_y);
		 c_start = -min(ioffset_x + this->offsetMaskCut_x, 0);
		 c_end = max(0, min(ioffset_x + this->offsetMaskCut_x + (int)this->maskrect.width, imagedestination.cols) -ioffset_x - this->offsetMaskCut_x);
		 //
		 if (imageinput.type() == CV_16UC1)
		 {
			 if (this->ImageMaskCut.cols < 8) {
				 grayimage_CopyRegion_16gray(imageinput, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					 typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			 }
			 else {
				 //判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
				 if ((this->ImageMaskCut.cols / 16 + this->ImageMaskCut.cols % 16) < (this->ImageMaskCut.cols / 8 + this->ImageMaskCut.cols % 8)) {
					 grayimage_CopyRegion_16gray_128(imageinput, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
						 typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
				 }
				 else {
					 grayimage_CopyRegion_16gray_128(imageinput, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
						 typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
				 }
			 }
		 }
		 else {
			 //
			 if (this->ImageMaskCut.cols < 16) {
				 grayimage_CopyRegion(imageinput, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					 typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			 }
			 else {
				 //判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
				 if ((this->ImageMaskCut.cols / 32 + this->ImageMaskCut.cols % 32) < (this->ImageMaskCut.cols / 16 + this->ImageMaskCut.cols % 16)) {
					 grayimage_CopyRegion_128(imageinput, this->ImageMaskCut, imagedestination, ioffset_x,ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
						 typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
				 }
				 else {
					 grayimage_CopyRegion_128(imageinput, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
						 typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
				 }
			 }
		 }
	}

	double time2 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());

	if (r_end - r_start < this->maskrect.height || c_end - c_start < this->maskrect.width) {
		return false;
	}
	return true;
}




//【2】复制一张彩色图的一部分到另一张彩色图上
bool CopyRegionTool::RunCopyRegion(cv::Mat& imageinput, cv::Mat& imagedestination,
	int typeOutsideMask, cv::Scalar coloroutside, double offset_x, double offset_y) {
	if (imageinput.channels() != imagedestination.channels() ||
		imageinput.type() != imagedestination.type() ||
		imageinput.channels() != 3) {
		return false;
	}
	//[1]
	//
	int ioffset_x = (int)round(offset_x);
	int ioffset_y = (int)round(offset_y);
	//[2]
	int r_start, r_end, c_start, c_end;
	if (this->flagMask == 0) {
		//无roi
		r_start = -min(ioffset_y, 0);
		r_end = max(0, min(ioffset_y+ imageinput.rows, imagedestination.rows) - ioffset_y);
		c_start = -min(ioffset_x, 0);
		c_end = max(0, min(ioffset_x+ imageinput.cols, imagedestination.cols) - ioffset_x);
		//
		cv::Rect r = cv::Rect(c_start, r_start, c_end - c_start, r_end - r_start);
		if (r.width > 0 && r.height > 0) {
			imageinput(r).copyTo(imagedestination(cv::Rect(r.x + ioffset_x, r.y + ioffset_y, r.width, r.height)));
		}
	}
	else {
		//有roi
		r_start = -min(ioffset_y + this->offsetMaskCut_y, 0);
		r_end = max(0, min(ioffset_y + this->offsetMaskCut_y + (int)this->maskrect.height, imagedestination.rows) - ioffset_y- this->offsetMaskCut_y);
		c_start = -min(ioffset_x + this->offsetMaskCut_x, 0);
		c_end = max(0, min(ioffset_x + this->offsetMaskCut_x + (int)this->maskrect.width, imagedestination.cols) - ioffset_x - this->offsetMaskCut_x);
		//
		if (this->ImageMaskCut.cols < 6) {
			colorimage_CopyRegion(imageinput, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
		}
		else {
			//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
			if ((this->ImageMaskCut.cols / 5 + this->ImageMaskCut.cols % 5) < (this->ImageMaskCut.cols / 5 + this->ImageMaskCut.cols % 5)) {
				colorimage_CopyRegion_128(imageinput, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
			}
			else {
				colorimage_CopyRegion_128(imageinput, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
			}
		}

	}

	
	if (r_end - r_start < this->maskrect.height || c_end - c_start < this->maskrect.width) {
		return false;
	}
	return true;
}



//【3】将灰度图的一部分赋固定灰度值
bool CopyRegionTool::RunCopyRegion(cv::Mat& imageinput, int gray, cv::Mat &imagedestination,  int typeOutsideMask, int grayvaloutside, double offset_x, double offset_y) {
	if (imageinput.channels() != imagedestination.channels() ||
		imageinput.type() != imagedestination.type() ||
		imageinput.channels() != 1) {
		return false;
	}
	//[1]
	//
	int ioffset_x = (int)round(offset_x);
	int ioffset_y = (int)round(offset_y);
	//[2]
	int r_start, r_end, c_start, c_end;
	if (this->flagMask == 0) {
		//无roi
		r_start = -min(ioffset_y, 0);
		r_end = max(0, min(ioffset_y + imageinput.rows, imagedestination.rows) - ioffset_y);
		c_start = -min(ioffset_x, 0);
		c_end = max(0, min(ioffset_x + imageinput.cols, imagedestination.cols) -ioffset_x);
		//
		cv::Rect r = cv::Rect(c_start, r_start, c_end - c_start, r_end - r_start);
		if (r.width > 0 && r.height > 0) {
			imageinput(r).copyTo(imagedestination(cv::Rect(r.x + ioffset_x, r.y + ioffset_y, r.width, r.height)));
		}
	}
	else {
		//有roi
		r_start = -min(ioffset_y + this->offsetMaskCut_y, 0);
		r_end = max(0, min(ioffset_y + this->offsetMaskCut_y +(int)this->maskrect.height, imagedestination.rows) - ioffset_y - this->offsetMaskCut_y);
		c_start = -min(ioffset_x + this->offsetMaskCut_x, 0);
		c_end = max(0, min(ioffset_x + this->offsetMaskCut_x + (int)this->maskrect.width, imagedestination.cols) -ioffset_x - this->offsetMaskCut_x);
		//
		if (imageinput.type() == CV_16UC1) {
			if (this->ImageMaskCut.cols < 8) {
				grayval_CopyRegion_16gray(gray, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
			else {
				//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
				if ((this->ImageMaskCut.cols / 16 + this->ImageMaskCut.cols % 16) < (this->ImageMaskCut.cols / 8 + this->ImageMaskCut.cols % 8)) {
					grayval_CopyRegion_16gray_128(gray, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
						typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
				}
				else {
					grayval_CopyRegion_16gray_128(gray, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
						typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
				}
			}
		}
		else {
			if (this->ImageMaskCut.cols < 16) {
				grayval_CopyRegion(gray, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
			else {
				//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
				if ((this->ImageMaskCut.cols / 32 + this->ImageMaskCut.cols % 32) < (this->ImageMaskCut.cols / 16 + this->ImageMaskCut.cols % 16)) {
					grayval_CopyRegion_128(gray, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
						typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
				}
				else {
					grayval_CopyRegion_128(gray, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
						typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
				}
			}
		}

	}
	
	if (r_end - r_start < this->maskrect.height || c_end - c_start < this->maskrect.width) {
		return false;
	}
	return true;
}




//【4】将彩色图的一部分赋固定颜色值
bool CopyRegionTool::RunCopyRegion(cv::Mat& imageinput,  cv::Scalar color, cv::Mat &imagedestination,  int typeOutsideMask, cv::Scalar coloroutside, double offset_x, double offset_y) {
	if (imageinput.channels() != imagedestination.channels() ||
		imageinput.type() != imagedestination.type() ||
		imageinput.channels() != 3) {
		return false;
	}
	//[1]
	//
	int ioffset_x = (int)round(offset_x);
	int ioffset_y = (int)round(offset_y);
	//[2]
	int r_start, r_end, c_start, c_end;
	if (this->flagMask == 0) {
		//无roi
		r_start = -min(ioffset_y, 0);
		r_end = max(0, min(ioffset_y + imageinput.rows, imagedestination.rows) - ioffset_y);
		c_start = -min(ioffset_x, 0);
		c_end = max(0, min(ioffset_x + imageinput.cols, imagedestination.cols) - ioffset_x);
		//
		cv::Rect r = cv::Rect(c_start, r_start, c_end - c_start, r_end - r_start);
		if (r.width > 0 && r.height > 0) {
			imageinput(r).copyTo(imagedestination(cv::Rect(r.x + ioffset_x, r.y + ioffset_y, r.width, r.height)));
		}
	}
	else {
		//有roi
		r_start = -min(ioffset_y + this->offsetMaskCut_y, 0);
		r_end = max(0, min(ioffset_y + this->offsetMaskCut_y + (int)this->maskrect.height, imagedestination.rows) - ioffset_y - this->offsetMaskCut_y);
		c_start = -min(ioffset_x + this->offsetMaskCut_x, 0);
		c_end = max(0, min(ioffset_x + this->offsetMaskCut_x + (int)this->maskrect.width, imagedestination.cols) - ioffset_x - this->offsetMaskCut_x);
		//
		if (this->ImageMaskCut.cols < 6) {
			color_CopyRegion(color, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
		}
		else {
			//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
			if ((this->ImageMaskCut.cols / 5 + this->ImageMaskCut.cols % 5) < (this->ImageMaskCut.cols / 5 + this->ImageMaskCut.cols % 5)) {
				color_CopyRegion_128(color, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
			}
			else {
				color_CopyRegion_128(color, this->ImageMaskCut, imagedestination, ioffset_x, ioffset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
			}
		}
	}

	

	if (r_end- r_start< this->maskrect.height || c_end - c_start < this->maskrect.width) {
		return false;
	}
	return true;
}








///////////////////////////////////////////////////////////////////////////【2】不输入目标图像
///////////////////////////////////////////////////////////////////////////【2-1】Polygon
//【1】截取灰度图的一部分生成一张新图
bool CopyRegionTool::RunCutRegion(cv::Mat& imageinput,
	cv::Mat &imageresult, int typeOutsideMask, int grayvaloutside) {
	if (imageinput.channels() != 1) {
		return false;
	}
	if (this->flagMask == 0) {
		imageresult = imageinput.clone();
		return true;
	}
	//[1]
	int offset_x = -(int)this->offsetMaskCut_x;
	int offset_y = -(int)this->offsetMaskCut_y;
	imageresult = cv::Mat::zeros(cv::Size(this->ImageMaskCut.cols , this->ImageMaskCut.rows), imageinput.type());
	//[3]
	int r_start = 0;
	int r_end = this->ImageMaskCut.rows;
	int c_start = 0;
	int c_end = this->ImageMaskCut.cols;
	if (imageinput.type() == CV_16UC1)
	{
		if (this->ImageMaskCut.cols < 8) {
			grayimage_CopyRegion_16gray(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
		}
		else {
			//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
			if (typeOutsideMask == 0) {
				typeOutsideMask = 1;
				grayvaloutside = 0;
			}
			if ((this->ImageMaskCut.cols / 16 + this->ImageMaskCut.cols % 16) < (this->ImageMaskCut.cols / 8 + this->ImageMaskCut.cols % 8)) {
				grayimage_CopyRegion_16gray_128(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
			else {
				grayimage_CopyRegion_16gray_128(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
		}

	}
	else
	{
		if (this->ImageMaskCut.cols < 16) {
			grayimage_CopyRegion(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
		}
		else {
			//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
			if (typeOutsideMask == 0) {
				typeOutsideMask = 1;
				grayvaloutside = 0;
			}
			if ((this->ImageMaskCut.cols / 32 + this->ImageMaskCut.cols % 32) < (this->ImageMaskCut.cols / 16 + this->ImageMaskCut.cols % 16)) {
				grayimage_CopyRegion_128(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
			else {
				grayimage_CopyRegion_128(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
		}
	}


	return true;
}




//【2】截取彩色图的一部分生成一张新图
bool CopyRegionTool::RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult, int typeOutsideMask, cv::Scalar coloroutside) {
	if (imageinput.channels() != 3) {
		return false;
	}
	if (this->flagMask == 0) {
		imageresult = imageinput.clone();
		return true;
	}
	////[1]
	int offset_x = -(int)this->offsetMaskCut_x;
	int offset_y = -(int)this->offsetMaskCut_y;
	imageresult = cv::Mat::zeros(cv::Size(this->ImageMaskCut.cols , this->ImageMaskCut.rows ), imageinput.type());

	
	//time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	////[3]
	//start = static_cast<double>(getTickCount());
	int r_start = 0;
	int r_end = this->ImageMaskCut.rows;
	int c_start = 0;
	int c_end = this->ImageMaskCut.cols;
	//

	if (this->ImageMaskCut.cols < 6) {
		colorimage_CopyRegion(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
			typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
	}
	else {
		//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
		if (typeOutsideMask == 0) {
			typeOutsideMask = 1;
			coloroutside = {0,0,0};
		}
		if ((this->ImageMaskCut.cols / 5 + this->ImageMaskCut.cols % 5) < (this->ImageMaskCut.cols / 5 + this->ImageMaskCut.cols % 5)) {
			colorimage_CopyRegion_128(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
		}
		else {
			colorimage_CopyRegion_128(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
		}
	}

	return true;
}



//【3】灰度图的一部分赋指定灰度成一张新图
bool CopyRegionTool::RunCutRegion(cv::Mat& imageinput, int gray, cv::Mat &imageresult, int typeOutsideMask, int grayvaloutside) {
	if (imageinput.channels() != 1) {
		return false;
	}
	if (this->flagMask == 0) {
		imageresult = imageinput.clone();
		return true;
	}
	////[2]
	//start = static_cast<double>(getTickCount());
	int offset_x = -(int)this->offsetMaskCut_x;
	int offset_y = -(int)this->offsetMaskCut_y;
	imageresult = cv::Mat::zeros(cv::Size(this->ImageMaskCut.cols , this->ImageMaskCut.rows), imageinput.type());
	//time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	////[3]
	//start = static_cast<double>(getTickCount());
	int r_start = 0;
	int r_end = this->ImageMaskCut.rows;
	int c_start = 0;
	int c_end = this->ImageMaskCut.cols;
	if (imageinput.type() == CV_16UC1)
	{
		if (this->ImageMaskCut.cols < 8) {
			grayval_CopyRegion_16gray(gray, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
		}
		else {
			if (typeOutsideMask == 0) {
				typeOutsideMask = 1;
				grayvaloutside = 0;
			}
			//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
			if ((this->ImageMaskCut.cols / 16 + this->ImageMaskCut.cols % 16) < (this->ImageMaskCut.cols / 8 + this->ImageMaskCut.cols % 8)) {
				grayval_CopyRegion_16gray_128(gray, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
			else {
				grayval_CopyRegion_16gray_128(gray, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
		}
	}
	else
	{
		if (this->ImageMaskCut.cols < 16) {
			grayval_CopyRegion(gray, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
		}
		else {
			//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
			if (typeOutsideMask == 0) {
				typeOutsideMask = 1;
				grayvaloutside = 0;
			}
			if ((this->ImageMaskCut.cols / 32 + this->ImageMaskCut.cols % 32) < (this->ImageMaskCut.cols / 16 + this->ImageMaskCut.cols % 16)) {
				grayval_CopyRegion_128(gray, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
			else {
				grayval_CopyRegion_128(gray, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
					typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
			}
		}

	}
	return true;
}



//【4】彩色图的一部分赋指定灰度成一张新图
bool CopyRegionTool::RunCutRegion(cv::Mat& imageinput,  cv::Scalar color, cv::Mat &imageresult, int typeOutsideMask, cv::Scalar coloroutside) {
	if (imageinput.channels() != 3) {
		return false;
	}
	if (this->flagMask == 0) {
		imageresult = imageinput.clone();
		return true;
	}
	////[2]
	//start = static_cast<double>(getTickCount());
	int offset_x = -(int)this->offsetMaskCut_x;
	int offset_y = -(int)this->offsetMaskCut_y;
	imageresult = cv::Mat::zeros(cv::Size(this->ImageMaskCut.cols , this->ImageMaskCut.rows ), imageinput.type());
	//time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	////[3]
	//start = static_cast<double>(getTickCount());
	int r_start = 0;
	int r_end = this->ImageMaskCut.rows;
	int c_start = 0;
	int c_end = this->ImageMaskCut.cols;
	//
	if (this->ImageMaskCut.cols < 6) {
		color_CopyRegion(color, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
			typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
	}
	else {
		//判断256和128哪个运算次数更少(256单次处理32个像素，128处理16个)
		if (typeOutsideMask == 0) {
			typeOutsideMask = 1;
			coloroutside = { 0,0,0 };
		}
		if ((this->ImageMaskCut.cols / 5 + this->ImageMaskCut.cols % 5) < (this->ImageMaskCut.cols / 5 + this->ImageMaskCut.cols % 5)) {
			color_CopyRegion_128(color, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
		}
		else {
			color_CopyRegion_128(color, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
				typeOutsideMask, coloroutside, r_start, r_end, c_start, c_end);
		}
	}

	return true;
}




