#include <immintrin.h>
#include"IPOneImageTool.h"



#define _mm256_floor_ps(val)      _mm256_round_ps((val), _MM_FROUND_FLOOR)
bool IPOneImageMultiplyConstant::RunIPOneImageMultiplyConstant_AVX(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	if (imageinput.channels() == 1) {
		if (this->InputDepth_MultiplyConstant == 0 && this->OutputDepth_MultiplyConstant == 0) {
			//输入8grey,输出8grey
			imageresult = cv::Mat(imageinput.size(), CV_8UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;

			////【实现1】
			//for (int r = 0; r < height; r++) {
			//	uchar* imageinput_data = imageinput.ptr<uchar>(r);
			//	uchar* imageresult_data = imageresult.ptr<uchar>(r);
			//	for (int c = 0; c < width; c++) {
			//		float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
			//		int inttemp = floor(temp);
			//		if (temp - inttemp > 0.4449) {
			//			inttemp++;
			//		}
			//		//
			//		if (this->OverflowMode_MultiplyConstant == 0) {
			//			imageresult_data[c] = min(max(inttemp, 0), 255);
			//		}
			//		else {
			//			imageresult_data[c] = inttemp %256;
			//		}
			//	}
			//}



			//【实现2】
			__m128 Constant = _mm_set1_ps(this->ConstantValue_MultiplyConstant);
			//
			for (int r = 0; r < height; r++) {
				uchar* imageinput_data = imageinput.ptr<uchar>(r);
				uchar* imageresult_data = imageresult.ptr<uchar>(r);
				int c;
				for (c = 0; c < width - 15; c += 4) {
					//读入数据和相乘
					__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data + c));
					__m128i p1aL_input_4i = _mm_shuffle_epi8(p1aL_input, move1_8);
					__m128 p1aL_input_4f = _mm_cvtepi32_ps(p1aL_input_4i);
					__m128 multiresult_4f = _mm_mul_ps(p1aL_input_4f, Constant);
					//对结果进行四舍五入
					__m128 multiresult_4f_floor = _mm_floor_ps(multiresult_4f);
					__m128 multiresult_4f_addtemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(multiresult_4f, multiresult_4f_floor), halfones), highBitsMask), fuones);
					__m128 multiresult_4f_round = _mm_add_ps(_mm_add_ps(multiresult_4f_floor, multiresult_4f_addtemp), ones);
					//__m128 multiresult_4f_round = _mm_round_ps(multiresult_4f, _MM_FROUND_TO_NEAREST_INT);
					//
					__m128i multiresult_4i = _mm_cvtps_epi32(multiresult_4f_round);
					//
					if (this->OverflowMode_MultiplyConstant == 0) {
						__m128i result = _mm_shuffle_epi8(_mm_min_epi32(highs, _mm_max_epi32(lows, multiresult_4i)), move2_8);
						_mm_storeu_si128((__m128i *)(imageresult_data + c), result);
					}
					else {
						__m128i result = _mm_shuffle_epi8(_mm_sub_epi32(multiresult_4i, _mm_slli_epi32(_mm_srli_epi32(multiresult_4i, 8), 8)), move2_8);
						_mm_storeu_si128((__m128i *)(imageresult_data + c), result);
					}
				}
				for (; c < width; c++) {
					float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
					int inttemp = floor(temp);
					if (temp - inttemp > 0.4449) {
						inttemp++;
					}
					//
					if (this->OverflowMode_MultiplyConstant == 0) {
						imageresult_data[c] = min(max(inttemp, 0), 255);
					}
					else {
						imageresult_data[c] = inttemp % 256;
					}
				}
			}
		}
		else if (this->InputDepth_MultiplyConstant == 0 && this->OutputDepth_MultiplyConstant == 1) {
			//输入8grey,输出16grey
			imageresult = cv::Mat(imageinput.size(), CV_16UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;

			//【实现1】
			for (int r = 0; r < height; r++) {
				uchar* imageinput_data = imageinput.ptr<uchar>(r);
				ushort* imageresult_data = imageresult.ptr<ushort>(r);
				for (int c = 0; c < width; c++) {
					float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
					int inttemp = floor(temp);
					if (temp - inttemp > 0.4449) {
						inttemp++;
					}
					//
					if (this->OverflowMode_MultiplyConstant == 0) {
						imageresult_data[c] = min(max(inttemp, 0), 65535);
					}
					else {
						imageresult_data[c] = inttemp % 65536;
					}
				}
			}
		}
		else if (this->InputDepth_MultiplyConstant == 1 && this->OutputDepth_MultiplyConstant == 0) {
			//输入16grey,输出8grey
			imageresult = cv::Mat(imageinput.size(), CV_8UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;
			for (int r = 0; r < height; r++) {
				ushort* imageinput_data = imageinput.ptr<ushort>(r);
				uchar* imageresult_data = imageresult.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
					int inttemp = floor(temp);
					if (temp - inttemp > 0.4449) {
						inttemp++;
					}
					if (this->OverflowMode_MultiplyConstant == 0) {
						imageresult_data[c] = min(max(inttemp, 0), 255);
					}
					else {
						imageresult_data[c] = inttemp % 256;
					}

				}
			}
		}
		else {
			//输入16grey,输出16grey
			imageresult = cv::Mat(imageinput.size(), CV_16UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;


			//【实现1】
			for (int r = 0; r < height; r++) {
				ushort* imageinput_data = imageinput.ptr<ushort>(r);
				ushort* imageresult_data = imageresult.ptr<ushort>(r);
				for (int c = 0; c < width; c++) {
					float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
					int inttemp = floor(temp);
					if (temp - inttemp > 0.4449) {
						inttemp++;
					}
					if (this->OverflowMode_MultiplyConstant == 0) {
						imageresult_data[c] = min(max(inttemp, 0), 65535);
					}
					else {
						imageresult_data[c] = inttemp % 65536;
					}
				}
			}

		}

	}
	else {
		//彩色图像
		imageresult = cv::Mat(imageinput.size(), imageinput.type());
		int height = imageinput.rows;
		int width = imageinput.cols;
		int stride = imageinput.step;
		int stride_result = imageresult.step;

		////【1】实现1
		//for (int r = 0; r < height; r++) {
		//	Vec3b* imageinput_data = imageinput.ptr<Vec3b>(r);
		//	Vec3b* imageresult_data = imageresult.ptr<Vec3b>(r);
		//	for (int c = 0; c < width; c++) {
		//		//
		//		float temp0 = (imageinput_data[c][0] * this->ConstantPlane0Value_MultiplyConstant);
		//		int inttemp0 = floor(temp0);
		//		if (temp0 - inttemp0 > 0.4449) {
		//			inttemp0++;
		//		}
		//		//
		//		float temp1 = (imageinput_data[c][1] * this->ConstantPlane1Value_MultiplyConstant);
		//		int inttemp1 = floor(temp1);
		//		if (temp1 - inttemp1 > 0.4449) {
		//			inttemp1++;
		//		}
		//		//
		//		float temp2 = (imageinput_data[c][2] * this->ConstantPlane2Value_MultiplyConstant);
		//		int inttemp2 = floor(temp2);
		//		if (temp2 - inttemp2 > 0.4449) {
		//			inttemp2++;
		//		}
		//		if (this->OverflowMode_MultiplyConstant == 0) {
		//			imageresult_data[c][0] = min(max(inttemp0, 0), 255);
		//			imageresult_data[c][1] = min(max(inttemp1, 0), 255);
		//			imageresult_data[c][2] = min(max(inttemp2, 0), 255);
		//		}
		//		else {
		//			imageresult_data[c][0] = inttemp0 % 256;
		//			imageresult_data[c][1] = inttemp1 % 256;
		//			imageresult_data[c][2] = inttemp2 % 256;
		//		}
		//	}
		//}



		////【2】实现2
		//uchar *imageinputdata = imageinput.data;
		//uchar *imageresultdata = imageresult.data;
		////
		//__m128 Constant = _mm_set_ps(0,this->ConstantPlane0Value_MultiplyConstant, this->ConstantPlane1Value_MultiplyConstant, this->ConstantPlane2Value_MultiplyConstant);
		//__m128 halfones = _mm_set1_ps(0.4449);
		//__m128 ones = _mm_set1_ps(1.0f);
		//__m128 fuones = _mm_set1_ps(-1.0f);
		//__m128 highBitsMask = _mm_set1_ps(1.0f);
		////
		//__m128i lows = _mm_set1_epi32(0);
		//__m128i highs = _mm_set1_epi32(255);
		////
		//__m128i move1_24 = _mm_setr_epi8(0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, -1, -1, -1, -1);
		//__m128i move2_24 = _mm_setr_epi8(0, 4, 8, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
		//for (int r = 0; r < height; r++) {
		//	uchar* imageinput_data = imageinputdata + r * stride;
		//	uchar* imageresult_data = imageresultdata + r * stride_result;
		//	//
		//	int c = 0;
		//	for (; c < width-5; c++) {
		//		//读入数据和相乘
		//		__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data + c*3));
		//		__m128i p1aL_input_3i = _mm_shuffle_epi8(p1aL_input, move1_24);
		//		__m128 p1aL_input_3f = _mm_cvtepi32_ps(p1aL_input_3i);
		//		__m128 multiresult_3f = _mm_mul_ps(p1aL_input_3f, Constant);
		//		//对结果进行四舍五入
		//		__m128 multiresult_3f_floor = _mm_floor_ps(multiresult_3f);
		//		__m128 multiresult_3f_addtemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(multiresult_3f, multiresult_3f_floor), halfones), highBitsMask), fuones);
		//		__m128 multiresult_3f_round = _mm_add_ps(_mm_add_ps(multiresult_3f_floor, multiresult_3f_addtemp), ones);
		//		//__m128 multiresult_4f_round = _mm_round_ps(multiresult_4f, _MM_FROUND_TO_NEAREST_INT);
		//		//
		//		__m128i multiresult_3i = _mm_cvtps_epi32(multiresult_3f_round);
		//		//
		//		if (this->OverflowMode_MultiplyConstant == 0) {
		//			__m128i result = _mm_shuffle_epi8(_mm_min_epi32(highs, _mm_max_epi32(lows, multiresult_3i)), move2_24);
		//			_mm_storeu_si128((__m128i *)(imageresult_data + c * 3), result);
		//		}
		//		else {
		//			__m128i result = _mm_shuffle_epi8(_mm_sub_epi32(multiresult_3i, _mm_slli_epi32(_mm_srli_epi32(multiresult_3i, 8), 8)), move2_24);
		//			_mm_storeu_si128((__m128i *)(imageresult_data + c * 3), result);
		//		}
		//	}
		//	
		//	for (; c < width; c++) {
		//		//
		//		float temp0 = (imageinput_data[c*3] * this->ConstantPlane2Value_MultiplyConstant);
		//		int inttemp0 = floor(temp0);
		//		if (temp0 - inttemp0 > 0.4449) {
		//			inttemp0++;
		//		}
		//		//
		//		float temp1 = (imageinput_data[c*3+1] * this->ConstantPlane1Value_MultiplyConstant);
		//		int inttemp1 = floor(temp1);
		//		if (temp1 - inttemp1 > 0.4449) {
		//			inttemp1++;
		//		}
		//		//
		//		float temp2 = (imageinput_data[c * 3 + 2] * this->ConstantPlane0Value_MultiplyConstant);
		//		int inttemp2 = floor(temp2);
		//		if (temp2 - inttemp2 > 0.4449) {
		//			inttemp2++;
		//		}
		//		if (this->OverflowMode_MultiplyConstant == 0) {
		//			imageresult_data[c * 3 + 0] = min(max(inttemp0, 0), 255);
		//			imageresult_data[c * 3 + 1] = min(max(inttemp1, 0), 255);
		//			imageresult_data[c * 3 + 2] = min(max(inttemp2, 0), 255);
		//		}
		//		else {
		//			imageresult_data[c * 3 + 0] = inttemp0 % 256;
		//			imageresult_data[c * 3 + 1] = inttemp1 % 256;
		//			imageresult_data[c * 3 + 2] = inttemp2 % 256;
		//		}
		//	}
		//}




		//【3】实现3
		uchar *imageinputdata = imageinput.data;
		uchar *imageresultdata = imageresult.data;
		//
		__m256 Constant = _mm256_set_ps(0, 0,
			this->ConstantPlane0Value_MultiplyConstant, this->ConstantPlane1Value_MultiplyConstant,
			this->ConstantPlane2Value_MultiplyConstant, this->ConstantPlane0Value_MultiplyConstant,
			this->ConstantPlane1Value_MultiplyConstant, this->ConstantPlane2Value_MultiplyConstant);
		__m256 halfones = _mm256_set1_ps(0.4449);
		__m256 ones = _mm256_set1_ps(1.0f);
		__m256 fuones = _mm256_set1_ps(-1.0f);
		__m256 highBitsMask = _mm256_set1_ps(1.0f);
		//
		__m256i lows = _mm256_set1_epi32(0);
		__m256i highs = _mm256_set1_epi32(255);
		//
		__m256i move1_24 = _mm256_setr_epi8(0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, -1, -1, -1, -1,
			2, -1, -1, -1, 3, -1, -1, -1, 4, -1, -1, -1, -1, -1, -1, -1);
		__m128i move2_24 = _mm_set_epi8(-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 10, 8, 6, 4, 2, 0);
		for (int r = 0; r < height; r++) {
			uchar* imageinput_data = imageinputdata + r * stride;
			uchar* imageresult_data = imageresultdata + r * stride_result;
			//
			int c = 0;
			for (; c < width - 3; c += 2) {
				//读入数据和相乘
				__m128i p1aL_input = _mm_load_si128((__m128i *)(imageinput_data + c * 3));

				__m256i int32Reg = _mm256_cvtepu8_epi32(p1aL_input);
				__m256 p1aL_input_3f = _mm256_cvtepi32_ps(int32Reg);


				//__m256i p1aL_input_3i = _mm256_shuffle_epi8(p1aL_input, move1_24);
				//__m256 p1aL_input_3f = _mm256_cvtepi32_ps(p1aL_input_3i);
				__m256 multiresult_3f = _mm256_mul_ps(p1aL_input_3f, Constant);
				//对结果进行四舍五入
				//[1]
				/*__m256 multiresult_3f_floor = _mm256_floor_ps(multiresult_3f);
				__m256 multiresult_3f_addtemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(multiresult_3f, multiresult_3f_floor), halfones, _CMP_LE_OS), highBitsMask), fuones);
				__m256 multiresult_3f_round = _mm256_add_ps(_mm256_add_ps(multiresult_3f_floor, multiresult_3f_addtemp), ones);*/
				//[2]
				__m256 multiresult_3f_round = _mm256_round_ps(multiresult_3f, _MM_FROUND_TO_NEAREST_INT);
				//
				__m256i multiresult_3i = _mm256_cvtps_epi32(multiresult_3f_round);
				//
				if (this->OverflowMode_MultiplyConstant == 0) {
					__m256i intReg = _mm256_min_epi32(highs, _mm256_max_epi32(lows, multiresult_3i));
					// 将两个 __m128i 合并成一个
					__m128i result = _mm_shuffle_epi8(_mm_packs_epi32(_mm256_extracti128_si256(intReg, 0), _mm256_extracti128_si256(intReg, 1)), move2_24);
					_mm_store_si128((__m128i *)(imageresult_data + c * 3), result);
				}
				else {
					__m256i intReg = _mm256_sub_epi32(multiresult_3i, _mm256_slli_epi32(_mm256_srli_epi32(multiresult_3i, 8), 8));
					// 将两个 __m128i 合并成一个
					__m128i result = _mm_shuffle_epi8(_mm_packs_epi32(_mm256_extracti128_si256(intReg, 0), _mm256_extracti128_si256(intReg, 1)), move2_24);
					_mm_store_si128((__m128i *)(imageresult_data + c * 3), result);
				}
			}

			for (; c < width; c++) {
				//
				float temp0 = (imageinput_data[c * 3] * this->ConstantPlane2Value_MultiplyConstant);
				int inttemp0 = floor(temp0);
				if (temp0 - inttemp0 > 0.4449) {
					inttemp0++;
				}
				//
				float temp1 = (imageinput_data[c * 3 + 1] * this->ConstantPlane1Value_MultiplyConstant);
				int inttemp1 = floor(temp1);
				if (temp1 - inttemp1 > 0.4449) {
					inttemp1++;
				}
				//
				float temp2 = (imageinput_data[c * 3 + 2] * this->ConstantPlane0Value_MultiplyConstant);
				int inttemp2 = floor(temp2);
				if (temp2 - inttemp2 > 0.4449) {
					inttemp2++;
				}
				if (this->OverflowMode_MultiplyConstant == 0) {
					imageresult_data[c * 3 + 0] = min(max(inttemp0, 0), 255);
					imageresult_data[c * 3 + 1] = min(max(inttemp1, 0), 255);
					imageresult_data[c * 3 + 2] = min(max(inttemp2, 0), 255);
				}
				else {
					imageresult_data[c * 3 + 0] = inttemp0 % 256;
					imageresult_data[c * 3 + 1] = inttemp1 % 256;
					imageresult_data[c * 3 + 2] = inttemp2 % 256;
				}
			}
		}

	}

	return true;
}
