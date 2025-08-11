#include"pch.h"
#include"SurfaceFX_Calibration.h"






bool SurfaceFX_Calibration::setParameters(vector<float>& Slants_, vector<float>& Tilts_, ParametersSurfaceFx params) {
	if (Slants_.size() != Tilts_.size() || Slants_.size() < 3) {
		return false;
	}
	this->Slants.clear();
	this->Tilts.clear();
	//
	for (int i = 0; i < Slants_.size(); i++) {
		this->Slants.push_back(DEG2RAD(Slants_[i]));
		this->Tilts.push_back(DEG2RAD(Tilts_[i]));
	}
	//
	if (this->flagMask==0) {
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


/// <summary>
/// 光度立体法合成图像.
/// </summary>
int  SurfaceFX_Calibration::Run_PhotomMetric_Stereo(float*Albedo, float* NormalX, float* NormalY, float* NormalZ)
{

	//【0】
	int NumImages = this->image_size;
	if (NumImages < 3 || NumImages > 8)									return false;
	if ((this->image_height <= 0) || (this->image_width <= 0))				 return false;

	////【1】整理输入图像数据
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;

	//【2】根据输入的光源信息计算光源位置矩阵和转置光源位置矩阵	

	float*LightMatrix = new float[NumImages * 3];
	float* LightMatrixT = new float[NumImages * 3];



	//[2-1]通过Tilts和Slants参数计算归一化的光源矩阵：LightMatrix
	for (int Index = 0; Index < NumImages; Index++)
	{
		//
		//float Y = sin(Slants[Index])*cos(Tilts[Index]);			//	在XY平面上单位长度的X投影值，这里的角度指单位长度和X的夹角（逆时针）
		//float X = -sin(Slants[Index])*sin(Tilts[Index]);			//	在XY平面上单位长度的Y投影值，这里的角度指单位长度和X的夹角（逆时针）
		//float Z = cos(Slants[Index]);			//	在Z轴上和该单位长度成Slants夹角的垂直尺寸值。


		float X = sin(Slants[Index])*cos(Tilts[Index]);			//	在XY平面上单位长度的X投影值，这里的角度指单位长度和X的夹角（逆时针）
		float Y = -sin(Slants[Index])*sin(Tilts[Index]);			//	在XY平面上单位长度的Y投影值，这里的角度指单位长度和X的夹角（逆时针）
		float Z = cos(Slants[Index]);			//	在Z轴上和该单位长度成Slants夹角的垂直尺寸值。

		float Norm = sqrtf(X * X + Y * Y + Z * Z);			//	归一化
		LightMatrix[Index * 3 + 0] = (X / Norm);
		LightMatrix[Index * 3 + 1] = (Y / Norm);
		LightMatrix[Index * 3 + 2] = (Z / Norm);
	}
	//[2-2]计算光源矩阵的转置：LightMatrixT
	for (int Y = 0; Y < 3; Y++) {
		for (int X = 0; X < NumImages; X++) {
			LightMatrixT[Y * NumImages + X] = (LightMatrix[X * 3 + Y]);
		}
	}



	//【3】计算（L'* L） 的逆矩阵A_Inv
	float* A = new float[9];
	for (int i = 0; i < 9; i++) {
		A[i] = 0;
	}
	//[3-1]计算A = （L'* L）
	for (int Y = 0; Y < 3; Y++) {
		for (int X = 0; X < 3; X++) {
			for (int imageindex = 0; imageindex < NumImages; imageindex++) {
				A[Y * 3 + X] += LightMatrixT[Y*NumImages + imageindex] * LightMatrix[imageindex * 3 + X];
			}
		}
	}


	//[3-2]计算A的逆矩阵
	float* A_Inv = new float[9];
	int f_inv = IM_InvMatrix3X3(A, A_Inv);
	if (f_inv == false) {
		return 0;
	}


	//【4】
	if (NumImages == 3)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LineP0 = this->cpuinput_images + Y * Stride;
			unsigned char *LineP1 = this->cpuinput_images + this->image_length + Y * Stride;
			unsigned char *LineP2 = this->cpuinput_images + this->image_length * 2 + Y * Stride;
			float *LinePA = Albedo + Y * Stride;
			float * LinePG_X = NormalX + Y * Stride;
			float *LinePG_Y = NormalY + Y * Stride;
			float *LinePG_Z = NormalZ + Y * Stride;
			int X = 0;
			for (; X < Width; X++)
			{
				int V0 = LineP0[X], V1 = LineP1[X], V2 = LineP2[X];
				if ((V0 + V1 + V2) == 0)
				{
					LinePA[X] = 0;
					LinePG_X[X] = 0;
					LinePG_Y[X] = 0;
					LinePG_Z[X] = 0;
				}
				else
				{


					//	 b  = LT*I;
					float B0 = LightMatrixT[0] * V0 + LightMatrixT[1] * V1 + LightMatrixT[2] * V2;
					float B1 = LightMatrixT[3] * V0 + LightMatrixT[4] * V1 + LightMatrixT[5] * V2;
					float B2 = LightMatrixT[6] * V0 + LightMatrixT[7] * V1 + LightMatrixT[8] * V2;
					//	 g  = inv(A)*b;
					float G0 = A_Inv[0] * B0 + A_Inv[1] * B1 + A_Inv[2] * B2;
					float G1 = A_Inv[3] * B0 + A_Inv[4] * B1 + A_Inv[5] * B2;
					float G2 = A_Inv[6] * B0 + A_Inv[7] * B1 + A_Inv[8] * B2;
					//	R  = norm(g);
					float G = sqrtf(G0 * G0 + G1 * G1 + G2 * G2);
					LinePA[X] = G;
					//	N = g / R;
					LinePG_X[X] = G0 / G;
					LinePG_Y[X] = G1 / G;
					LinePG_Z[X] = G2 / G;
				}
			}
		}
	}
	else if (NumImages == 4)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LineP0 = this->cpuinput_images + Y * Stride;
			unsigned char *LineP1 = this->cpuinput_images + this->image_length + Y * Stride;
			unsigned char *LineP2 = this->cpuinput_images + this->image_length * 2 + Y * Stride;
			unsigned char *LineP3 = this->cpuinput_images + this->image_length * 3 + Y * Stride;
			float *LinePA = Albedo + Y * Stride;
			float * LinePG_X = NormalX + Y * Stride;
			float *LinePG_Y = NormalY + Y * Stride;
			float *LinePG_Z = NormalZ + Y * Stride;
			int X = 0;
			for (; X < Width; X++)
			{
				int V0 = LineP0[X], V1 = LineP1[X], V2 = LineP2[X], V3 = LineP3[X];
				if ((V0 + V1 + V2 + V3) == 0)			//	都是黑色，换个在实际的图片中有可能大面积存在
				{
					LinePA[X] = 0;
					LinePG_X[X] = 0;
					LinePG_Y[X] = 0;
					LinePG_Z[X] = 0;
				}
				else
				{
					float B0 = LightMatrixT[0] * V0 + LightMatrixT[1] * V1 + LightMatrixT[2] * V2 + LightMatrixT[3] * V3;
					float B1 = LightMatrixT[4] * V0 + LightMatrixT[5] * V1 + LightMatrixT[6] * V2 + LightMatrixT[7] * V3;
					float B2 = LightMatrixT[8] * V0 + LightMatrixT[9] * V1 + LightMatrixT[10] * V2 + LightMatrixT[11] * V3;
					float G0 = A_Inv[0] * B0 + A_Inv[1] * B1 + A_Inv[2] * B2;
					float G1 = A_Inv[3] * B0 + A_Inv[4] * B1 + A_Inv[5] * B2;
					float G2 = A_Inv[6] * B0 + A_Inv[7] * B1 + A_Inv[8] * B2;
					float G = sqrtf(G0 * G0 + G1 * G1 + G2 * G2);
					LinePA[X] = G;
					LinePG_X[X] = G0 / G;
					LinePG_Y[X] = G1 / G;
					LinePG_Z[X] = G2 / G;
				}
			}
		}




		////testcode
		//cv::Mat PA(Height,Width,CV_32FC1, Albedo);
		//cv::Mat PG_X(Height, Width, CV_32FC1, NormalX);
		//cv::Mat PG_Y(Height, Width, CV_32FC1, NormalY);
		//cv::Mat PG_Z(Height, Width, CV_32FC1, NormalZ);
		////
		//cv::Mat image1(Height, Width, CV_8UC1, this->cpuinput_images);
		//cv::Mat image2(Height, Width, CV_8UC1, this->cpuinput_images + this->image_length * 1);
		//cv::Mat image3(Height, Width, CV_8UC1, this->cpuinput_images + this->image_length * 2);
		//cv::Mat image4(Height, Width, CV_8UC1, this->cpuinput_images + this->image_length * 3);





	}
	else if (NumImages == 5)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LineP0 = this->cpuinput_images + Y * Stride;
			unsigned char *LineP1 = this->cpuinput_images + this->image_length + Y * Stride;
			unsigned char *LineP2 = this->cpuinput_images + this->image_length * 2 + Y * Stride;
			unsigned char *LineP3 = this->cpuinput_images + this->image_length * 3 + Y * Stride;
			unsigned char *LineP4 = this->cpuinput_images + this->image_length * 4 + Y * Stride;
			float *LinePA = Albedo + Y * Stride;
			float * LinePG_X = NormalX + Y * Stride;
			float *LinePG_Y = NormalY + Y * Stride;
			float *LinePG_Z = NormalZ + Y * Stride;
			//
			int X = 0;
			for (; X < Width; X++)
			{
				int V0 = LineP0[X], V1 = LineP1[X], V2 = LineP2[X], V3 = LineP3[X], V4 = LineP4[X];
				if ((V0 + V1 + V2 + V3 + V4) == 0)			//	都是黑色，换个在实际的图片中有可能大面积存在
				{
					LinePA[X] = 0;
					LinePG_X[X] = 0;
					LinePG_Y[X] = 0;
					LinePG_Z[X] = 0;
				}
				else
				{
					float B0 = LightMatrixT[0] * V0 + LightMatrixT[1] * V1 + LightMatrixT[2] * V2 + LightMatrixT[3] * V3 + LightMatrixT[4] * V4;
					float B1 = LightMatrixT[5] * V0 + LightMatrixT[6] * V1 + LightMatrixT[7] * V2 + LightMatrixT[8] * V3 + LightMatrixT[9] * V4;
					float B2 = LightMatrixT[10] * V0 + LightMatrixT[11] * V1 + LightMatrixT[12] * V2 + LightMatrixT[13] * V3 + LightMatrixT[14] * V4;
					float G0 = A_Inv[0] * B0 + A_Inv[1] * B1 + A_Inv[2] * B2;
					float G1 = A_Inv[3] * B0 + A_Inv[4] * B1 + A_Inv[5] * B2;
					float G2 = A_Inv[6] * B0 + A_Inv[7] * B1 + A_Inv[8] * B2;
					float G = sqrtf(G0 * G0 + G1 * G1 + G2 * G2);
					LinePA[X] = G;
					LinePG_X[X] = G0 / G;
					LinePG_Y[X] = G1 / G;
					LinePG_Z[X] = G2 / G;
				}
			}
		}
	}
	else if (NumImages == 6)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LineP0 = this->cpuinput_images + Y * Stride;
			unsigned char *LineP1 = this->cpuinput_images + this->image_length + Y * Stride;
			unsigned char *LineP2 = this->cpuinput_images + this->image_length * 2 + Y * Stride;
			unsigned char *LineP3 = this->cpuinput_images + this->image_length * 3 + Y * Stride;
			unsigned char *LineP4 = this->cpuinput_images + this->image_length * 4 + Y * Stride;
			unsigned char *LineP5 = this->cpuinput_images + this->image_length * 5 + Y * Stride;
			float *LinePA = Albedo + Y * Stride;
			float * LinePG_X = NormalX + Y * Stride;
			float *LinePG_Y = NormalY + Y * Stride;
			float *LinePG_Z = NormalZ + Y * Stride;
			//
			int X = 0;
			for (; X < Width; X++)
			{
				int V0 = LineP0[X], V1 = LineP1[X], V2 = LineP2[X], V3 = LineP3[X], V4 = LineP4[X], V5 = LineP5[X];
				if ((V0 + V1 + V2 + V3 + V4 + V5) == 0)			//	都是黑色，换个在实际的图片中有可能大面积存在
				{
					LinePA[X] = 0;
					LinePG_X[X] = 0;
					LinePG_Y[X] = 0;
					LinePG_Z[X] = 0;
				}
				else
				{
					float B0 = LightMatrixT[0] * V0 + LightMatrixT[1] * V1 + LightMatrixT[2] * V2 + LightMatrixT[3] * V3 + LightMatrixT[4] * V4 + LightMatrixT[5] * V5;
					float B1 = LightMatrixT[6] * V0 + LightMatrixT[7] * V1 + LightMatrixT[8] * V2 + LightMatrixT[9] * V3 + LightMatrixT[10] * V4 + LightMatrixT[11] * V5;
					float B2 = LightMatrixT[12] * V0 + LightMatrixT[13] * V1 + LightMatrixT[14] * V2 + LightMatrixT[15] * V3 + LightMatrixT[16] * V4 + LightMatrixT[17] * V5;
					float G0 = A_Inv[0] * B0 + A_Inv[1] * B1 + A_Inv[2] * B2;
					float G1 = A_Inv[3] * B0 + A_Inv[4] * B1 + A_Inv[5] * B2;
					float G2 = A_Inv[6] * B0 + A_Inv[7] * B1 + A_Inv[8] * B2;
					float G = sqrtf(G0 * G0 + G1 * G1 + G2 * G2);
					LinePA[X] = G;
					LinePG_X[X] = G0 / G;
					LinePG_Y[X] = G1 / G;
					LinePG_Z[X] = G2 / G;
				}
			}
		}
	}
	else if (NumImages == 7)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LineP0 = this->cpuinput_images + Y * Stride;
			unsigned char *LineP1 = this->cpuinput_images + this->image_length + Y * Stride;
			unsigned char *LineP2 = this->cpuinput_images + this->image_length * 2 + Y * Stride;
			unsigned char *LineP3 = this->cpuinput_images + this->image_length * 3 + Y * Stride;
			unsigned char *LineP4 = this->cpuinput_images + this->image_length * 4 + Y * Stride;
			unsigned char *LineP5 = this->cpuinput_images + this->image_length * 5 + Y * Stride;
			unsigned char *LineP6 = this->cpuinput_images + this->image_length * 6 + Y * Stride;
			float *LinePA = Albedo + Y * Stride;
			float * LinePG_X = NormalX + Y * Stride;
			float *LinePG_Y = NormalY + Y * Stride;
			float *LinePG_Z = NormalZ + Y * Stride;
			//
			int X = 0;
			for (; X < Width; X++)
			{
				int V0 = LineP0[X], V1 = LineP1[X], V2 = LineP2[X], V3 = LineP3[X], V4 = LineP4[X], V5 = LineP5[X], V6 = LineP6[X];
				if ((V0 + V1 + V2 + V3 + V4 + V5 + V6) == 0)			//	都是黑色，换个在实际的图片中有可能大面积存在
				{
					LinePA[X] = 0;
					LinePG_X[X] = 0;
					LinePG_Y[X] = 0;
					LinePG_Z[X] = 0;
				}
				else
				{
					float B0 = LightMatrixT[0] * V0 + LightMatrixT[1] * V1 + LightMatrixT[2] * V2 + LightMatrixT[3] * V3 + LightMatrixT[4] * V4 + LightMatrixT[5] * V5 + LightMatrixT[6] * V6;
					float B1 = LightMatrixT[7] * V0 + LightMatrixT[8] * V1 + LightMatrixT[9] * V2 + LightMatrixT[10] * V3 + LightMatrixT[11] * V4 + LightMatrixT[12] * V5 + LightMatrixT[13] * V6;
					float B2 = LightMatrixT[14] * V0 + LightMatrixT[15] * V1 + LightMatrixT[16] * V2 + LightMatrixT[17] * V3 + LightMatrixT[18] * V4 + LightMatrixT[19] * V5 + LightMatrixT[20] * V6;
					float G0 = A_Inv[0] * B0 + A_Inv[1] * B1 + A_Inv[2] * B2;
					float G1 = A_Inv[3] * B0 + A_Inv[4] * B1 + A_Inv[5] * B2;
					float G2 = A_Inv[6] * B0 + A_Inv[7] * B1 + A_Inv[8] * B2;
					float G = sqrtf(G0 * G0 + G1 * G1 + G2 * G2);
					LinePA[X] = G;
					LinePG_X[X] = G0 / G;
					LinePG_Y[X] = G1 / G;
					LinePG_Z[X] = G2 / G;
				}
			}
		}
	}
	else if (NumImages == 8)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LineP0 = this->cpuinput_images + Y * Stride;
			unsigned char *LineP1 = this->cpuinput_images + this->image_length + Y * Stride;
			unsigned char *LineP2 = this->cpuinput_images + this->image_length * 2 + Y * Stride;
			unsigned char *LineP3 = this->cpuinput_images + this->image_length * 3 + Y * Stride;
			unsigned char *LineP4 = this->cpuinput_images + this->image_length * 4 + Y * Stride;
			unsigned char *LineP5 = this->cpuinput_images + this->image_length * 5 + Y * Stride;
			unsigned char *LineP6 = this->cpuinput_images + this->image_length * 6 + Y * Stride;
			unsigned char *LineP7 = this->cpuinput_images + this->image_length * 7 + Y * Stride;
			float *LinePA = Albedo + Y * Stride;
			float * LinePG_X = NormalX + Y * Stride;
			float *LinePG_Y = NormalY + Y * Stride;
			float *LinePG_Z = NormalZ + Y * Stride;
			//
			int X = 0;
			for (; X < Width; X++)
			{
				int V0 = LineP0[X], V1 = LineP1[X], V2 = LineP2[X], V3 = LineP3[X], V4 = LineP4[X], V5 = LineP5[X], V6 = LineP6[X], V7 = LineP7[X];
				if ((V0 + V1 + V2 + V3 + V4 + V5 + V6 + V7) == 0)			//	都是黑色，换个在实际的图片中有可能大面积存在
				{
					LinePA[X] = 0;
					LinePG_X[X] = 0;
					LinePG_Y[X] = 0;
					LinePG_Z[X] = 0;
				}
				else
				{
					float B0 = LightMatrixT[0] * V0 + LightMatrixT[1] * V1 + LightMatrixT[2] * V2 + LightMatrixT[3] * V3 + LightMatrixT[4] * V4 + LightMatrixT[5] * V5 + LightMatrixT[6] * V6 + LightMatrixT[7] * V7;
					float B1 = LightMatrixT[8] * V0 + LightMatrixT[9] * V1 + LightMatrixT[10] * V2 + LightMatrixT[11] * V3 + LightMatrixT[12] * V4 + LightMatrixT[13] * V5 + LightMatrixT[14] * V6 + LightMatrixT[15] * V7;
					float B2 = LightMatrixT[16] * V0 + LightMatrixT[17] * V1 + LightMatrixT[18] * V2 + LightMatrixT[19] * V3 + LightMatrixT[20] * V4 + LightMatrixT[21] * V5 + LightMatrixT[22] * V6 + LightMatrixT[23] * V7;
					float G0 = A_Inv[0] * B0 + A_Inv[1] * B1 + A_Inv[2] * B2;
					float G1 = A_Inv[3] * B0 + A_Inv[4] * B1 + A_Inv[5] * B2;
					float G2 = A_Inv[6] * B0 + A_Inv[7] * B1 + A_Inv[8] * B2;
					float G = sqrtf(G0 * G0 + G1 * G1 + G2 * G2);
					LinePA[X] = G;
					LinePG_X[X] = G0 / G;
					LinePG_Y[X] = G1 / G;
					LinePG_Z[X] = G2 / G;
				}
			}
		}
	}



	//【5】资源回收
	delete[] LightMatrix;
	delete[] LightMatrixT;
	delete[] A;
	delete[] A_Inv;

	return true;
}



static void GetKernalFromSmooth_Gauss(int Smooth, int& KernalSize, double& Sigma) {
	KernalSize = (Smooth * 3 + 1) / 2 * 2 + 1;
	Sigma = sqrt(Smooth*(Smooth + 2)) / 2;
}




int  SurfaceFX_Calibration::Run(cv::Mat& outMat_Albedomap, cv::Mat& outMat_Derivatemap, cv::Mat& outMat_DerivatemapAbs,
	cv::Mat& outMat_NormalX, cv::Mat& outMat_NormalY, cv::Mat& outMat_NormalZ, cv::Mat& outMat_NormalMix, cv::Mat& outMat_Heightmap) {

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
		flag = this->IM_Normalize_cpu_simple(ImageAlbedo_, Albedomap, this->EmphasizeCoeff_albedo, this->BaseGrayval_albedo);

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

		//
		if (this->SmoothKernalSize > 0) {
			cv::Mat gx(Height, Width, CV_32FC1, ImagedivergenceX_);
			cv::Mat gy(Height, Width, CV_32FC1, ImagedivergenceY_);
			cv::Mat gaussx(Height, Width, CV_32FC1, ImagedivergenceXGauss_);
			cv::Mat gaussy(Height, Width, CV_32FC1, ImagedivergenceYGauss_);
			double sigma__;
			int KernalSize;
			GetKernalFromSmooth_Gauss(this->SmoothKernalSize, KernalSize, sigma__);
			cv::GaussianBlur(gx, gaussx, cv::Size(KernalSize, KernalSize), sigma__, sigma__);
			cv::GaussianBlur(gy, gaussy, cv::Size(KernalSize, KernalSize), sigma__, sigma__);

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