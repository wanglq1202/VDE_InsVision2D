#include"pch.h"
#include "SurfaceFX_UnCalibration.h"






bool SurfaceFX_UnCalibration::setParameters(ParametersSurfaceFx params) {
	//
	if (this->flagMask == 0) {
		this->image_size = params.InputImageNums;
		this->image_width = params.InputImageWidth;
		this->image_height = params.InputImageHeight;
		this->image_stride = params.InputImageStride;   /// sizeof(uint8_t)
		this->image_length = this->image_height*this->image_stride;   //* sizeof(uint8_t)
	}
	else {
		this->image_size = params.InputImageNums;
		this->image_width = this->maskrect.width;
		this->image_height = this->maskrect.height;
		this->image_stride = this->maskrect.width;  /// sizeof(uint8_t)
		this->image_length = this->image_height*this->image_stride;   //* sizeof(uint8_t)
	}
	//
	this->Sigma = 1.0;
	//
	this->IfOutAlbedo = params.Flag& ALBEDO_ENABLED;
	this->IfOutDerivate = params.Flag& DERIVATE_ENABLED;
	this->IfOutDerivateAbs = params.Flag& DERIVATEABS_ENABLED;
	this->IfOutHeightMap = params.Flag& HEIGHTMAP_ENABLED;
	this->IfOutNormalX = params.Flag& NORMALX_ENABLED;
	this->IfOutNormalY = params.Flag& NORMALY_ENABLED;
	this->IfOutNormalZ = params.Flag& NORMALZ_ENABLED;
	this->IfOutNormalMix = params.Flag& NORMALMIX_ENABLED;
	//
	this->DerivateComponent = params.DerivateComponent;
	this->SmoothKernalSize = params.SmoothKernalSize;
	//
	this->MaxIteration = params.MaxIteration;
	//
	this->BaseGrayval_albedo = params.BaseGrayval_albedo;
	this->EmphasizeCoeff_albedo = params.EmphasizeCoeff_albedo;
	this->BaseGrayval_derivate = params.BaseGrayval_derivate;
	this->EmphasizeCoeff_derivate = params.EmphasizeCoeff_derivate;
	this->BaseGrayval_derivateabs = params.BaseGrayval_derivateabs;
	this->EmphasizeCoeff_derivateabs = params.EmphasizeCoeff_derivateabs;
	this->BaseGrayval_normalx = params.BaseGrayval_normalx;
	this->EmphasizeCoeff_normalx = params.EmphasizeCoeff_normalx;
	this->BaseGrayval_normaly = params.BaseGrayval_normaly;
	this->EmphasizeCoeff_normaly = params.EmphasizeCoeff_normaly;
	this->BaseGrayval_normalz = params.BaseGrayval_normalz;
	this->EmphasizeCoeff_normalz = params.EmphasizeCoeff_normalz;
	this->BaseGrayval_normalmix = params.BaseGrayval_normalmix;
	this->EmphasizeCoeff_normalmix = params.EmphasizeCoeff_normalmix;
	//
	this->BaseGrayval_heightmap = params.BaseGrayval_heightmap;
	this->EmphasizeCoeff_heightmap = params.EmphasizeCoeff_heightmap;
	//
	return true;
}






int SurfaceFX_UnCalibration::Run_PhotomMetric_Stereo(float*Albedo, float* NormalX, float* NormalY, float* NormalZ){
	//【0】
	int NumImages = this->image_size;
	if (NumImages < 3 || NumImages > 8)									return false;
	if ((this->image_height <= 0) || (this->image_width <= 0))				 return false;

	////【1】整理输入图像数据
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;



	Eigen::MatrixXf eigenMatrix(NumImages, Height * Width);
	for (int k = 0; k < NumImages; k++) {
		uchar* dataimagek = this->cpuinput_images + this->image_length*k;
		int idx = 0;
		for (int i = 0; i < Height; ++i) {
			uchar* data = dataimagek + i * Stride;
			for (int j = 0; j < Width; ++j) {
				eigenMatrix(k, idx++) = data[j];
			}
		}
	}



	////【实现2】BDCSVD
	//Eigen::JacobiSVD<Eigen::MatrixXf> svd(eigenMatrix, Eigen::ComputeThinV);   //Eigen::ComputeFullU |
	//Eigen::VectorXf singularValues = svd.singularValues();
	//int rank = 3;
	//Eigen::MatrixXf S_prime = Eigen::MatrixXf::Zero(rank, rank);
	//for (int i = 0; i < rank; ++i) {
	//	S_prime(i, i) = singularValues(i);
	//}
	//Eigen::MatrixXf sqrtS = S_prime.llt().matrixL();
	//Eigen::MatrixXf V = svd.matrixV()*sqrtS;


	Eigen::JacobiSVD<Eigen::MatrixXf> svd(eigenMatrix, Eigen::ComputeThinV);   //BDCSVD
	Eigen::MatrixXf V = svd.matrixV();


	int idx = 0;
	//
	float EV_index0, EV_index1, EV_index2, EV_index3;
	for (int i = 0; i < Height; i++) {
		float* NormalX_data = NormalX + i * Width;
		float* NormalY_data = NormalY + i * Width;
		float* NormalZ_data = NormalZ + i * Width;
		float* Albedo_data = Albedo + i * Width;
		//
		for (int j = 0; j < Width; j++) {
			EV_index0 = V(idx, 0);
			EV_index1 = V(idx, 1);
			EV_index2 = V(idx, 2);
			//
			Albedo_data[j] = EV_index0;
			//
			if (abs(EV_index0) > 0.0000001) {
				NormalX_data[j] = EV_index1 / EV_index0;
				NormalY_data[j] = -EV_index2 / EV_index0;
				NormalZ_data[j] = EV_index0;
			}
			else {
				NormalX_data[j] = 0;
				NormalY_data[j] = 0;
				NormalZ_data[j] = 0;
			}

			idx++;
		}
	}

	////处理第一行、最后一行，第一列、最后一列
	if (Width > 2 && Height > 2) {
		for (int i = 0; i < Width; i++) {
			NormalX[i] = NormalX[i + Width];
			NormalY[i] = NormalY[i + Width];
			NormalZ[i] = NormalZ[i + Width];
			//
			Albedo[i] = Albedo[i + Width];
		}
	}
	Albedo[0] = Albedo[1];




	//zhangyuantest
	cv::Mat albedomat(Height, Width,CV_32FC1, Albedo,Width*4);
	float minA, maxA;
	this->IM_GetMinMaxValue(Albedo, Width, Height, Width, minA, maxA);
	for (int i = 0; i < Height; i++) {
		float* Albedo_data = Albedo + i * Width;
		for (int j = 0; j < Width; j++) {
			Albedo_data[j] = 0.5*(minA + maxA) -Albedo_data[j];
		}
	}

	return 1;
}



void GetKernalFromSmooth_Gauss(int Smooth, int& KernalSize, double& Sigma) {
	KernalSize = (Smooth * 3 + 1) / 2 * 2 + 1;
	Sigma = sqrt(Smooth*(Smooth + 2)) / 2;
}


int  SurfaceFX_UnCalibration::Run(cv::Mat& outMat_Albedomap, cv::Mat& outMat_Derivatemap, cv::Mat& outMat_DerivatemapAbs, cv::Mat& outMat_NormalX, cv::Mat& outMat_NormalY, cv::Mat& outMat_NormalZ, cv::Mat& outMat_NormalMix, cv::Mat& outMat_Heightmap) {
	bool flag;

	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;
	//
	float  *ImageAlbedo_ = intermediate_result_float_0;
	float  *ImageNormalX_ = intermediate_result_float_1;
	float  *ImageNormalY_ = intermediate_result_float_2;
	float  *ImageNormalZ_ = intermediate_result_float_3;
	float  *ImagedivergenceX_ = intermediate_result_float_4;
	float  *ImagedivergenceY_ = intermediate_result_float_5;
	float  *ImagedivergenceXGauss_ = intermediate_result_float_6;
	float  *ImagedivergenceYGauss_ = intermediate_result_float_7;
	float  *HeightMap = intermediate_result_float_8;
	//
	flag = this->Run_PhotomMetric_Stereo(ImageAlbedo_, ImageNormalX_, ImageNormalY_, ImageNormalZ_);
	if (flag == false) {
		return false;
	}


	if (this->IfOutAlbedo != 0) {
		unsigned char* Albedomap = intermediate_result_uchar_0;
		flag = this->IM_Normalize_cpu(ImageAlbedo_, Albedomap, this->EmphasizeCoeff_albedo);

		outMat_Albedomap = cv::Mat(this->image_height, this->image_width, CV_8UC1, Albedomap);
	}


	if (this->IfOutNormalX != 0 || this->IfOutNormalMix != 0) {
		unsigned char* NormalXmap = intermediate_result_uchar_1;

		flag = this->IM_Normalize_cpu_simple(ImageNormalX_, NormalXmap, this->EmphasizeCoeff_normalx, this->BaseGrayval_normalx);
		if (flag == false) {
			return false;
		}
		else {
			outMat_NormalX = cv::Mat(this->image_height, this->image_width, CV_8UC1, NormalXmap);
		}
	}

	if (this->IfOutNormalY != 0 || this->IfOutNormalMix != 0) {
		unsigned char* NormalYmap = intermediate_result_uchar_2;

		flag = this->IM_Normalize_cpu_simple(ImageNormalY_, NormalYmap, this->EmphasizeCoeff_normaly, this->BaseGrayval_normaly);
		if (flag == false) {
			return false;
		}
		else {
			outMat_NormalY = cv::Mat(this->image_height, this->image_width, CV_8UC1, NormalYmap);
		}
	}

	if (this->IfOutNormalZ != 0 || this->IfOutNormalMix != 0) {
		unsigned char* NormalZmap = intermediate_result_uchar_3;
		flag = this->IM_Normalize_cpu_simple(ImageNormalZ_, NormalZmap, this->EmphasizeCoeff_normalz, this->BaseGrayval_normalz);

		//}
		if (flag == false) {
			return false;
		}
		else {
			outMat_NormalZ = cv::Mat(this->image_height, this->image_width, CV_8UC1, NormalZmap);
		}
	}


	if (this->IfOutNormalMix != 0) {
		vector<cv::Mat> mats{ outMat_NormalX ,
			outMat_NormalY,
			outMat_NormalZ };
		cv::merge(mats, outMat_NormalMix);
	}



	//【2.输出梯度图】
	if (this->IfOutDerivate != 0 || this->IfOutDerivateAbs) {
		this->IM_Derivate_Vector_Field(ImageNormalX_, ImageNormalY_, ImagedivergenceX_, ImagedivergenceY_);


		//////testcode
		//Mat nx = cv::Mat(this->image_height, this->image_width, CV_32FC1, ImageNormalX_);
		//Mat ny = cv::Mat(this->image_height, this->image_width, CV_32FC1, ImageNormalY_);
		//Mat nxny = abs(nx) + abs(ny);
		//Mat nxny_8 = cv::Mat(this->image_height, this->image_width, CV_8UC1);
		//this->IM_Normalize_cpu(nxny.ptr<float>(0), nxny_8.data, 1);
		////

		/*Mat nx = cv::Mat(this->image_height, this->image_width, CV_32FC1, ImageNormalX_);
		Mat p_nx;
		cv::pyrDown(nx, p_nx);
		cv::pyrDown(p_nx, p_nx);
		cv::pyrDown(p_nx, p_nx);
		cv::pyrDown(p_nx, p_nx);
		resize(p_nx, p_nx,cv::Size(this->image_width, this->image_height));
		Mat ny = cv::Mat(this->image_height, this->image_width, CV_32FC1, ImageNormalY_);
		Mat p_ny;
		cv::pyrDown(ny, p_ny);
		cv::pyrDown(p_ny, p_ny);
		cv::pyrDown(p_ny, p_ny);
		cv::pyrDown(p_ny, p_ny);
		resize(p_ny, p_ny, cv::Size(this->image_width, this->image_height));
		this->IM_Derivate_Vector_Field_cpu(p_nx.ptr<float>(0), p_ny.ptr<float>(0), ImagedivergenceX_, ImagedivergenceY_);*/



		//
		if (this->SmoothKernalSize > 0) {
			//this->IM_GaussBlurF_cpu(ImagedivergenceX_, ImagedivergenceXGauss_, Width, Height, Stride, this->SmoothKernalSize);
			//this->IM_GaussBlurF_cpu(ImagedivergenceY_, ImagedivergenceYGauss_, Width, Height, Stride, this->SmoothKernalSize);

			cv::Mat gx(Height, Width, CV_32FC1, ImagedivergenceX_);
			cv::Mat gy(Height, Width, CV_32FC1, ImagedivergenceY_);
			cv::Mat gaussx(Height, Width, CV_32FC1, ImagedivergenceXGauss_);
			cv::Mat gaussy(Height, Width, CV_32FC1, ImagedivergenceYGauss_);
			double sigma__;
			int KernalSize;
			GetKernalFromSmooth_Gauss(this->SmoothKernalSize, KernalSize, sigma__);
			cv::GaussianBlur(gx, gaussx, cv::Size(KernalSize, KernalSize), sigma__, sigma__);
			cv::GaussianBlur(gy, gaussy, cv::Size(KernalSize, KernalSize), sigma__, sigma__);
			//cv::bilateralFilter(gx, gaussx,9, 50, 50);
			//cv::bilateralFilter(gy, gaussy, 9, 50, 50);

		}
		else {
			ImagedivergenceXGauss_ = ImagedivergenceX_;
			ImagedivergenceYGauss_ = ImagedivergenceY_;
		}




		//
		//常规归一化
		if (this->IfOutDerivate != 0) {
			unsigned char* DerivateXmap = intermediate_result_uchar_4;
			unsigned char* DerivateYmap = intermediate_result_uchar_5;
			//
			flag = this->IM_Normalize_cpu_simple(ImagedivergenceXGauss_, DerivateXmap, this->EmphasizeCoeff_derivate, this->BaseGrayval_derivate);
			flag = this->IM_Normalize_cpu_simple(ImagedivergenceYGauss_, DerivateYmap, this->EmphasizeCoeff_derivate, this->BaseGrayval_derivate);
			//
			unsigned char* Derivatemap = intermediate_result_uchar_6;
			//
			flag = this->IM_Add_simple(DerivateXmap, DerivateYmap, Derivatemap, -this->BaseGrayval_derivate);
			//
			outMat_Derivatemap = cv::Mat(this->image_height, this->image_width, CV_8UC1, Derivatemap);
			////高斯滤波
			//if (this->SmoothKernalSize > 0) {
			//	double sigma__;
			//	int KernalSize = this->SmoothKernalSize * 2 + 1;
			//	GetSigmaFromKernalSize_Gauss(KernalSize, sigma__);
			//	cv::GaussianBlur(outMat_Derivatemap, outMat_Derivatemap, Size(KernalSize, KernalSize), sigma__*2, sigma__*2);
			//}
		}
		//绝对值归一化
		if (this->IfOutDerivateAbs != 0) {
			unsigned char* DerivateXmapAbs = intermediate_result_uchar_4;
			unsigned char* DerivateYmapAbs = intermediate_result_uchar_5;
			//
			flag = this->IM_Normalize_base_abs_cpu_simple(ImagedivergenceXGauss_, DerivateXmapAbs, this->EmphasizeCoeff_derivateabs, this->BaseGrayval_derivateabs);
			flag = this->IM_Normalize_base_abs_cpu_simple(ImagedivergenceYGauss_, DerivateXmapAbs, this->EmphasizeCoeff_derivateabs, this->BaseGrayval_derivateabs);
			//
			unsigned char* DerivatemapAbs = intermediate_result_uchar_7;
			flag = this->IM_Add_simple(DerivateXmapAbs, DerivateXmapAbs, DerivatemapAbs, -this->BaseGrayval_derivateabs);
			//
			outMat_DerivatemapAbs = cv::Mat(this->image_height, this->image_width, CV_8UC1, DerivatemapAbs);
		}
	}




	//【3.输出高度图】
	if (this->IfOutHeightMap != 0) {
		flag = this->IM_GetHeightmap(ImageNormalX_, ImageNormalY_, HeightMap);
		if (flag == false) {
			return false;
		}
		//
		unsigned short* HeightMap16 = intermediate_result_ushort;
		this->IM_Normalize_16_cpu(HeightMap, HeightMap16);
		outMat_Heightmap = cv::Mat(this->image_height, this->image_width, CV_16UC1, HeightMap16);
	}



	this->currentimageindex = 0;
	return true;
}