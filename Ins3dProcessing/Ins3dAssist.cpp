#include"pch.h"
#include"Ins3dAssist.h"

//[1]16range图像截图
bool Ins3dAssist::RunCutRegion_Rectangle(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat &imageinputresult, cv::Mat &imagemaskresult, cv::Rect rectangle,double& offsetx, double& offsety) {
	if (imageinput.channels() != 1 || imageinput.cols == 0 || imageinput.rows == 0) {
		return false;
	}
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	cv::Rect rectangle_in_image;
	rectangle_in_image.x = min(max(0, rectangle.x), width - 1);
	rectangle_in_image.y = min(max(0, rectangle.y), height - 1);
	rectangle_in_image.width = min(max(0, rectangle.x + rectangle.width), width - 1) - rectangle_in_image.x;
	rectangle_in_image.height = min(max(0, rectangle.y + rectangle.height), height - 1) - rectangle_in_image.y;
	//
	if (rectangle_in_image.width > 0 && rectangle_in_image.height > 0) {
		imageinputresult = imageinput(rectangle_in_image).clone();
		imagemaskresult = imagemask(rectangle_in_image).clone();
	}
	//
	offsetx = rectangle_in_image.x;
	offsety = rectangle_in_image.y;
	return true;
}





bool Ins3dAssist::RunCutRegion_RotatedRect_Standard(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat &imageinputresult, cv::Mat &imagemaskresult, cv::RotatedRect rectangle, int GrayvalFilled, double& offsetx, double& offsety) {
	if (imageinput.channels() != 1 || imageinput.cols == 0 || imageinput.rows == 0) {
		return false;
	}
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	InsPolygon Polygons;
	Polygons.points = points_RotatedRect(rectangle);
	double  maskx, masky, maskwidth, maskheight;
	int flag = InsVision2DBase::CreateMaskCut(Polygons, width, height, 1, 1, maskx, masky, maskwidth, maskheight);
	if (flag==0) {
		return false;
	}
	//
	flag = RunCutRegion(imageinput, imageinputresult, 1, GrayvalFilled);
	flag = RunCutRegion(imagemask, imagemaskresult, 1, 0);
	//
	offsetx = maskx;
	offsety = masky;
	return true;
}





bool Ins3dAssist::RunCutRegion_RotatedRect_Fast(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat &imageinputresult, cv::Mat &imagemaskresult, cv::RotatedRect rectangle, int GrayvalFilled, double& offsetx, double& offsety) {
	if (imageinput.channels() != 1 || imageinput.cols == 0 || imageinput.rows == 0) {
		return false;
	}
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	InsPolygon Polygons;
	Polygons.points = points_RotatedRect(rectangle);
	double  maskx, masky, maskwidth, maskheight;
	int flag = InsVision2DBase::CreateMaskCut_fast(Polygons, width, height, 1, 1, maskx, masky, maskwidth, maskheight);
	if (flag == 0) {
		return false;
	}
	//
	flag = RunCutRegion(imageinput, imageinputresult, 1, GrayvalFilled);
	flag = RunCutRegion(imagemask, imagemaskresult, 1, 0);
	//
	offsetx = maskx;
	offsety = masky;
	return true;
}












void Ins3dAssist::grayimage_CopyRegion_16gray_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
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



void Ins3dAssist::grayimage_CopyRegion_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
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








bool Ins3dAssist::RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult, int typeOutsideMask, int grayvaloutside) {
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
	imageresult = cv::Mat::zeros(cv::Size(this->ImageMaskCut.cols, this->ImageMaskCut.rows), imageinput.type());
	//[3]
	int r_start = 0;
	int r_end = this->ImageMaskCut.rows;
	int c_start = 0;
	int c_end = this->ImageMaskCut.cols;
	if (imageinput.type() == CV_16UC1)
	{
		if (typeOutsideMask == 0) {
			typeOutsideMask = 1;
			grayvaloutside = 0;
		}
		grayimage_CopyRegion_16gray_128(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
			typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);


	}
	else
	{
		if (typeOutsideMask == 0) {
			typeOutsideMask = 1;
			grayvaloutside = 0;
		}
		grayimage_CopyRegion_128(imageinput, this->ImageMaskCut, imageresult, offset_x, offset_y, this->offsetMaskCut_x, this->offsetMaskCut_y,
			typeOutsideMask, grayvaloutside, r_start, r_end, c_start, c_end);
	}


	return true;
}




















////////////////////////////////
void Ins3dAssist::HuMoments_ins(const cv::Moments& m, double hu[7])
{

	double t0 = m.nu30 + m.nu12;
	double t1 = m.nu21 + m.nu03;

	double q0 = t0 * t0, q1 = t1 * t1;

	double n4 = 4 * m.nu11;
	double s = m.nu20 + m.nu02;
	double d = m.nu20 - m.nu02;

	hu[0] = s;
	hu[1] = d * d + n4 * m.nu11;
	hu[3] = q0 + q1;
	hu[5] = d * (q0 - q1) + n4 * t0 * t1;

	t0 *= q0 - 3 * q1;
	t1 *= 3 * q0 - q1;

	q0 = m.nu30 - 3 * m.nu12;
	q1 = 3 * m.nu21 - m.nu03;

	hu[2] = q0 * q0 + q1 * q1;
	hu[4] = q0 * t0 + q1 * t1;
	hu[6] = q1 * t0 - q0 * t1;
}




double Ins3dAssist::matchShapes_ins(vector<cv::Point2f>& contour1, vector<cv::Point2f>& contour2, int method, double)
{
	double ma[7], mb[7];
	int i, sma, smb;
	double eps = 1.e-5;
	double mmm;
	double result = 0;
	bool anyA = false, anyB = false;

	HuMoments_ins(moments(contour1), ma);
	HuMoments_ins(moments(contour2), mb);

	switch (method)
	{
	case 1:
		for (i = 0; i < 7; i++)
		{
			double ama = fabs(ma[i]);
			double amb = fabs(mb[i]);

			if (ama > 0)
				anyA = true;
			if (amb > 0)
				anyB = true;

			if (ma[i] > 0)
				sma = 1;
			else if (ma[i] < 0)
				sma = -1;
			else
				sma = 0;
			if (mb[i] > 0)
				smb = 1;
			else if (mb[i] < 0)
				smb = -1;
			else
				smb = 0;

			if (ama > eps && amb > eps)
			{
				ama = 1. / (sma * log10(ama));
				amb = 1. / (smb * log10(amb));
				result += fabs(-ama + amb);
			}
		}
		break;

	case 2:
		for (i = 0; i < 7; i++)
		{
			double ama = fabs(ma[i]);
			double amb = fabs(mb[i]);

			if (ama > 0)
				anyA = true;
			if (amb > 0)
				anyB = true;

			if (ma[i] > 0)
				sma = 1;
			else if (ma[i] < 0)
				sma = -1;
			else
				sma = 0;
			if (mb[i] > 0)
				smb = 1;
			else if (mb[i] < 0)
				smb = -1;
			else
				smb = 0;

			if (ama > eps && amb > eps)
			{
				ama = sma * log10(ama);
				amb = smb * log10(amb);
				result += fabs(-ama + amb);
			}
		}
		break;

	case 3:
		for (i = 0; i < 7; i++)
		{
			double ama = fabs(ma[i]);
			double amb = fabs(mb[i]);

			if (ama > 0)
				anyA = true;
			if (amb > 0)
				anyB = true;

			if (ma[i] > 0)
				sma = 1;
			else if (ma[i] < 0)
				sma = -1;
			else
				sma = 0;
			if (mb[i] > 0)
				smb = 1;
			else if (mb[i] < 0)
				smb = -1;
			else
				smb = 0;

			if (ama > eps && amb > eps)
			{
				ama = sma * log10(ama);
				amb = smb * log10(amb);
				mmm = fabs((ama - amb) / ama);
				if (result < mmm)
					result = mmm;
			}
		}
		break;
	default:
		return 0;
	}

	//If anyA and anyB are both true, the result is correct.
	//If anyA and anyB are both false, the distance is 0, perfect match.
	//If only one is true, then it's a false 0 and return large error.
	if (anyA != anyB)
		result = DBL_MAX;

	return result;
}
