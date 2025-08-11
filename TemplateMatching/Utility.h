#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <math.h>
#include <nmmintrin.h>					//	使用sse4.2就足够了
#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <list>
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"

#include <immintrin.h>  // AVX
#include <xmmintrin.h> // SSE

using namespace std;

# pragma region 常数及数据结构

#define TM_EPS				0.000001f
#define TM_PI				3.1415926535897932384626433832795f
#define TM_Epslion			2.2204460492503131e-016f 


//	考虑后期还要增加一些返回值代码，以便更为方便的查找错误
#define TM_STATUS_OK						0
#define TM_STATUS_INVALIDPARAMETER			1
#define TM_STATUS_OUTOFMEMORY				2
#define TM_STATUS_NULLREFRENCE				3
#define TM_STATUS_NOTIMPLEMENTED			4
#define TM_STATUS_NOTSUPPORTED				5
#define TM_STATUS_UNKNOWNERROR				6
#define TM_STATUS_SM_NOTENOUGHFEATURES		7
#define TM_STATUS_IsRunning		8
#define TM_STATUS_IsTraining		9


#define TM_Max(a, b) (((a) > (b)) ? (a): (b))
#define TM_Min(a, b) (((a) > (b)) ? (b): (a))
#define WIDTHBYTES(bytes) (((bytes * 8) + 31) / 32 * 4)	


#	ifndef _WIN64
#		define IntPtr   int
#	else          /* LLP64 data model */
#		define IntPtr    long long 
#	endif


struct PointF
{
	float X;
	float Y;
};

struct LineF
{
	PointF Start;
	PointF End;
};


struct StartEnd
{
	int				Start;					//	行程编码的起点
	int				End;					//	行程编码的终点（包含在内）
	bool			Reserved;
};


struct RectangleI
{
	int			Left;
	int			Right;
	int			Top;
	int			Bottom;
};


struct MatchResult							//	匹配的结果
{
	float			Col;					//	匹配点的X坐标
	float			Row;					//	匹配点的Y坐标		
	int				AngleIndex;				//	匹配点的角度索引值
	int				ScaleRIndex;			//	匹配点的尺度索引值，NCC里未使用
	int				ScaleCIndex;			//	匹配点的尺度索引值，NCC是未使用	
	float			Score;					//	匹配点的得分
	int				Reserved0;				//	保留值
	int				Reserved1;
};

struct HBitmap								//	位图结构
{
	int				Width;					//	位图宽度
	int				Height;					//	位图高度
	int				Stride;					//	位图扫描行大小，字节为单位
	unsigned char	*Data;					//	位图数据
	int				Reserved;				//	保留扩展使用
};

struct TM_File_Header
{
	int				Flag;
	int				Version;				//	版本号		
	int				Size;					//	这个NCC文件占用的实际字节数
	unsigned int	Crc;					//	文件的CRC32校验码
	int				Compression;			//	是否使用RLE压缩
	int				Reserved0;				//	保留值
	int				Reserved1;				//	保留值
};

#pragma endregion



#pragma region Shape相关结构


#define TM_Optimization_Point_Reduction_Auto	0
#define TM_Optimization_Point_Reduction_None	1
#define TM_Optimization_Point_Reduction_High	2
#define TM_Optimization_Point_Reduction_Medium	3
#define TM_Optimization_Point_Reduction_Low		4


#define TM_Metric_Use_Polarity					0
#define TM_Metric_Ignore_Global_Polarity		1
#define TM_Metric_Ignore_Local_Polarity			2



struct Shape_Contours						//	形状模板的轮廓（未旋转的模板）
{
	int				Width;					//	图像的宽度
	int				Height;					//	图像的宽度
	int				PointAmount;			//	图像有效边缘点的数量
	float			*PosX;					//	图像有效边缘点的X坐标
	float			*PosY;					//	图像有效边缘点的Y坐标
	float			*Angle;					//	图像的梯度方向角度（0到360度范围）
	RectangleI		Rect;					//	有效点的最小外接矩形
	int				Reserved;				//	保留用
};

struct Shape_RotatedTemplate			//	旋转后的模板数据
{
	int 			Left;					//	旋转后有效坐标点相对于旋转原图的左上角X坐标
	int				Top;					//	旋转后有效坐标点相对于旋转原图的左上角Y坐标
	int				Width;					//	旋转后有效坐标点的宽度
	int				Height;					//	旋转后有效坐标点的高度
	int				PointAmount;			//	有效边缘点的数量
	unsigned short  *PosX;					//	有效边缘点的X坐标
	unsigned short  *PosY;					//	有效边缘点的Y坐标
	float			*GradientX;				//	边缘点的X方向归一化梯度
	float			*GradientY;				//	边缘点的Y方向归一化梯度
	int				Reserved;				//	保留用
};

struct Shape_Node						//	每层Shape节点相关信息
{
	int				Width;					//	这一层的基础宽度，就是没有旋转的模板图的大小
	int				Height;					//	这一层的基础高度，就是没有旋转的模板图的大小
	int				AngleAmount;			//	这一层需要旋转的角度数量
	int				ScaleRAmount;			//	这一层需要缩放的尺度数量
	int				ScaleCAmount;			//	这一层需要缩放的尺度数量
	float			*Angle;					//	这一层对应的每个角度值
	float			*ScaleR;				//	这一层对应的每个尺度值
	float			*ScaleC;				//	这一层对应的每个尺度值
	Shape_RotatedTemplate *NSRT;			//	这一层对应的旋转图像及其信息
	int				Reserved;				//	保留用
};

struct Shape_Model							//	Shape模型		
{
	int				Flag;					//	模型文件的标志
	int				Width;					//	模板的宽度
	int				Height;					//	模板的高度
	int				NumLevels;				//	金字塔的层数
	int				AutoLevels;				//	自动计算的层数,NumLevels的值不可以大于AutoLevels
	float			AngleStart;				//	起始角度
	float			AngleExtent;			//	搜索的角度范围
	float			AngleStep;				//	角度步长
	float			ScaleRMin;				//	最小的缩放值
	float			ScaleRMax;				//	最大的缩放值
	float			ScaleRStep;				//	缩放的步长
	float			ScaleCMin;				//	最小的缩放值
	float			ScaleCMax;				//	最大的缩放值
	float			ScaleCStep;				//	缩放的步长
	int				LowThreshold;			//	边缘梯度的低阈值
	int				HighThreshold;			//	边缘梯度的高阈值
	int				MinContrast;			//	边缘梯度小于该值则得分为0
	int				Metric;					//	极性的度量标准
	int				MinComponentSize;		//	最小组件尺寸
	int				Pregeneration;			//	是否预生成模型
	Shape_Node		*Node;					//	对应的NGV节点数据
	Shape_Contours	*Contours;				//	每一层对应的轮廓
	int				Reserved;				//	保留项
	Shape_Contours	ContoursSubPixel;				//	亚像素匹配用到的不经过任何跳点的完整轮廓
};



#pragma endregion



#pragma region 基础的优化的数学函数

//	计算整数的绝对值。
inline int TM_Abs(int V)
{
	return (V ^ (V >> 31)) - (V >> 31);
}
//	将整数限幅到字节数据类型。
inline unsigned char TM_ClampToByte(int Value)			//	现代PC还是这样直接写快些
{
	if (Value < 0)
		return 0;
	else if (Value > 255)
		return 255;
	else
		return (unsigned char)Value;
}

//	将整形的Value值限定在Min和Max内,可取Min或者Max的值。
inline int TM_ClampI(int Value, int Min, int Max)
{
	if (Value < Min)
		return Min;
	else if (Value > Max)
		return Max;
	else
		return Value;
}

//	将整形的Value值限定在Min和Max内,可取Min或者Max的值。

inline float TM_ClampF(float Value, float Min, float Max)
{
	if (Value < Min)
		return Min;
	else if (Value > Max)
		return Max;
	else
		return Value;
}


inline double TM_ClampD(double Value, double Min, double Max)
{
	if (Value < Min)
		return Min;
	else if (Value > Max)
		return Max;
	else
		return Value;
}


//	将大于0的浮点数四舍五入然后限幅至字节范围内。
inline unsigned char TM_ClampFHtoByte(float Value)
{
	int V = (int)(Value + 0.5f);
	if (V > 255)
		return 255;
	else
		return (unsigned char)V;
}

//	将浮点数限幅到字节数据类型。
inline unsigned char TM_ClampFtoByte(float Value)
{
	return TM_ClampToByte((int)(Value + 0.5f));
}


//	交换浮点数据
inline void TM_SwapD(double &A, double &B)
{
	double C = A;	A = B;	B = C;
}

//	交换整形数据
inline void TM_SwapI(int &A, int &B)
{
	int C = A;	A = B;	B = C;
}

inline bool TM_InRange(int T, int Min, int Max)
{
	return (T >= Min && T <= Max);
}

/// 浮点取余，注意Y不能为0。
inline float TM_ModF(float X, float Y)
{
	int D = (int)(X / Y);
	X -= D * Y;
	if (X < 0)
		return X + Y;
	return X;
}

inline float TM_AbsF(float V)
{
	int I = ((*(int *)&V) & 0x7fffffff);
	return (*(float *)&I);
}


//	角度的范围时[0,360]度，按逆时针计算，比如第一现象的范围是[0,90],第二象限是[90,180]
inline float TM_Atan2(float y, float x)
{
	#define Atan2_P1		57.2836237138097f
	#define Atan2_P3		-18.6674461046136f
	#define Atan2_P5		8.91400013312981f
	#define Atan2_P7		-2.53972455324809f
	float ax = TM_AbsF(x), ay = TM_AbsF(y);
	float a, c, c2;
	if (ax >= ay)
	{
		c = ay / (ax + (float)2.2204460492503131e-016f);
		c2 = c * c;
		a = (((Atan2_P7 * c2 + Atan2_P5) * c2 + Atan2_P3) * c2 + Atan2_P1) * c;
	}
	else
	{
		c = ax / (ay + (float)TM_Epslion);
		c2 = c * c;
		a = 90.f - (((Atan2_P7 * c2 + Atan2_P5) * c2 + Atan2_P3)*c2 + Atan2_P1) * c;
	}
	if (x < 0)
		a = 180.f - a;
	if (y < 0)
		a = 360.f - a;
	return a;
}


/// <summary>
/// 获取最大的金字塔的层数，返回为0则表示数据有问题。
/// </summary>
/// <param name="Width">原始数据宽度。</param>
/// <param name="Height">原始数据的高度。</param>
/// <param name="Height">金字塔的最小尺寸。</param>
inline int TM_GetMaxPyramidLevel(int Width, int Height, int MinSize)
{
	if (Width <= 0 || Height <= 0 || MinSize <= 0) return 0;
	int Min = TM_Min(Width, Height);
	int Level = 0;
	while (Min >= MinSize)
	{
		Level++;
		if (Min == 1) break;
		Min = (Min + 1) >> 1;
	}
	return Level;
}

/// <summary>
/// 获取某层的金字塔的的尺寸，注意如果不能被2整除时，是需要向上取整的，比如101->51->26->13->7->4->2->1。
/// </summary>
/// <param name="Width">原始数据宽度。</param>
/// <param name="Height">原始数据的高度。</param>
/// <param name="Height">金字塔的层数。</param>
inline void TM_GetPyramidSize(int Width, int Height, int Level, int &PyramidW, int &PyramidH)
{
	PyramidW = Width; PyramidH = Height;
	for (int Y = 0; Y < Level; Y++)
	{
		PyramidW = (PyramidW + 1) >> 1;		//	测试发现这里还是要这样+1效果更为稳妥
		PyramidH = (PyramidH + 1) >> 1;
	}
}






inline void TM_GetResizeSize(int Width, int Height, int granularitysize, int &PyramidW, int &PyramidH)
{
	PyramidW = Width/ granularitysize;
	PyramidH = Height/ granularitysize;
}










/// <summary>
/// 按照Tile方式进行数据的扩展，得到扩展后在原尺寸中的位置，以0为下标。
/// </summary>
inline int TM_GetTilePos(int Length, int Pos)
{
	if (Pos < 0)
	{
		do
		{
			Pos += Length;
		} while (Pos < 0);
	}
	else if (Pos >= Length)
	{
		do
		{
			Pos -= Length;
		} while (Pos >= Length);
	}
	return Pos;
}

/// <summary>
/// 按照Mirror方式进行数据的扩展，得到扩展后在原尺寸中的位置，以0为下标，边缘处为中心,类似于OPCNCV的fedcba|abcdefgh|hgfedcb这种镜像。  
///	但是还是做了扩展，当镜像的数据超出1倍以上的范围时，我们的镜像会更加完美，比如abcdefgh做左右各2倍的径向结果为：  2016.9.26  修复
///	abcdefgh|hgfedcba|abcdefgh|hgfedcba|abcdefgh,而注释掉代码则生成 hgfedcba|hgfedcba|abcdefgh|hgfedcba|hgfedcba，显然第一种更合理
///
/// </summary>
inline int TM_GetMirrorPos(int Length, int Pos)
{
	Pos = TM_GetTilePos(Length + Length, Pos);
	if (Pos >= Length)	Pos = Length + Length - 1 - Pos;
	return Pos;
}


#pragma endregion



#pragma region 扩展的SSE指令


//	4个有符号的32位的数据相加的和。
inline int _mm_hsum_epi32(__m128i V)						//	V3 V2 V1 V0
{
	//	实测这个速度要快些，_mm_extract_epi32最慢。
	__m128i T = _mm_add_epi32(V, _mm_srli_si128(V, 8));		//	V3+V1			V2+V0		V1		V0		
	T = _mm_add_epi32(T, _mm_srli_si128(T, 4));				//	V3+V1+V2+V0		V2+V0+V1	V1+V0	V0	
	return _mm_cvtsi128_si32(T);							//	提取低位	
}

//	4个浮点数相加的和。
inline float _mm_hsum_ps(__m128 V)								//	V3 V2 V1 V0
{
	__m128 T = _mm_hadd_ps(V, _mm_setzero_ps());				//	V3+V2			V1+V0		0		0
	T = _mm_hadd_ps(T, _mm_setzero_ps());						//	V3+V2+V1+V0		0			0		0
	int S = _mm_extract_ps(T, 0);								//	提取低位	
	return *((float *)&(S));
}

//	16位有符号数据的比较
inline __m128i _mm_cmpge_epi16(__m128i a, __m128i b)
{
	return _mm_cmpeq_epi16(_mm_max_epi16(a, b), a);
}

//	16位有符号数据的比较
inline __m128i _mm_cmple_epi16(__m128i a, __m128i b)
{
	return _mm_cmpge_epi16(b, a);
}

//	a >= l and a <= h时，返回true 
inline __m128i _mm_inrange_epi16(__m128i a, __m128i l, __m128i h)		//	还是整个快一些
{
	return _mm_and_si128(_mm_cmpge_epi16(a, l), _mm_cmple_epi16(a, h));
}

//	保存P的高8位数据到指针p中
inline void _mm_storeh_epi64(__m128i *P, __m128i Q)
{
	_mm_storel_epi64(P, _mm_srli_si128(Q, 8));
}
//	将4个32位整形变量数据打包到4个字节数据中
inline void _mm_storesi128_4char(unsigned char *Dest, __m128i P)
{
	__m128i T = _mm_packs_epi32(P, P);
	*((int *)Dest) = _mm_cvtsi128_si32(_mm_packus_epi16(T, T));
}

//	四个浮点数的除法a/b，如果b中某个分量为0，则对应位置返回0值
inline __m128 _mm_divz_ps(__m128 a, __m128 b)
{
	//return _mm_blendv_ps(_mm_div_ps(a, b), _mm_setzero_ps(), _mm_cmpeq_ps(b, _mm_setzero_ps()));
	return _mm_and_ps(_mm_div_ps(a, b), _mm_cmpneq_ps(b, _mm_setzero_ps()));
}

//	
inline float _mm_extract_pf(__m128 a, int Index)
{
	int V = 0;
	if (Index == 0)
		V = _mm_extract_ps(a, 0);
	else if (Index == 1)
		V = _mm_extract_ps(a, 1);
	else if (Index == 2)
		V = _mm_extract_ps(a, 2);
	else
		V = _mm_extract_ps(a, 3);
	return *((float *)&(V));
}


inline __m256 _mm256_abs_ps(__m256 x)
{
	// 定义掩码，清除符号位，保留其他位
	const __m256 mask = _mm256_castsi256_ps(_mm256_set1_epi32(0x7FFFFFFF));
	return _mm256_and_ps(x, mask);
}
inline double _mm256_hsum_ps(__m256 v)
{
	alignas(32) float vals[8];
	_mm256_store_ps(vals, v);
	double sum = 0.0;
	for (int i = 0; i < 8; i++)
	{
		sum += (double)vals[i];
	}
	return sum;
}


inline __m128 _mm_abs_ps(__m128 v)
{
	static const int i = 0x7fffffff;
	float mask = *(float*)&i;
	return _mm_and_ps(v, _mm_set_ps1(mask));
}
//	无符号字节数据右移7位
inline __m128i _mm_srli7_epu8(__m128i v)
{
	v = _mm_srli_epi16(v, 7);
	v = _mm_and_si128(v, _mm_set1_epi8(0x01));
	return v;
}
//	无符号字节数据右移四位
inline __m128i _mm_srli4_epu8(__m128i v)
{
	v = _mm_srli_epi16(v, 4);
	v = _mm_and_si128(v, _mm_set1_epi8(0x0f));
	return v;
}

//	求负数
inline __m128 _mm_neg_ps(__m128 a)
{
	return _mm_sub_ps(_mm_setzero_ps(), a);
}

inline __m128 _mm_sign_ps(__m128 a, __m128 b)
{
	return _mm_blendv_ps(a, _mm_neg_ps(a), _mm_cmplt_ps(b, _mm_setzero_ps()));
}
inline __m128 _mm_sinf_ps(__m128 x)
{
	//const float PI = 3.14159265358979323846f;
	__m128 t = _mm_mul_ps(_mm_cvtepi32_ps(_mm_cvttps_epi32(_mm_mul_ps(_mm_add_ps(_mm_sign_ps(x, x), _mm_set1_ps(PI)), _mm_set1_ps(1.0f / (2 * PI))))), _mm_set1_ps(2 * PI));
	__m128 v = _mm_sub_ps(x, _mm_sign_ps(t, x));			//	先要限制在[-pi,pi]之间，否则结果不对, 见TM_Sin函数
	__m128 y = _mm_mul_ps(v, _mm_sub_ps(_mm_set1_ps(4.0f / PI), _mm_mul_ps(_mm_set1_ps(4.0f / (PI * PI)), _mm_abs_ps(v))));
	return _mm_mul_ps(y, _mm_add_ps(_mm_set1_ps(0.775f), _mm_mul_ps(_mm_set1_ps(0.225f), _mm_abs_ps(y))));
}

//	高精度的快速cos函数,但是精度还是不够
inline __m128 _mm_cosf_ps(__m128 x)
{
	return _mm_sinf_ps(_mm_add_ps(x, _mm_set1_ps(3.14159265358979323846f * 0.5f)));
}






inline bool are_m128i_equal(__m128i a, __m128i b) {
	__m128i result = _mm_cmpeq_epi8(a, b);
	int mask = _mm_movemask_epi8(result);
	return mask == 0xFFFF;
}


/* evaluation of 4 sines at onces, using only SSE1+MMX intrinsics so
it runs also on old athlons XPs and the pentium III of your grand
mother.
The code is the exact rewriting of the cephes sinf function.
Precision is excellent as long as x < 8192 (I did not bother to
take into account the special handling they have for greater values
-- it does not return garbage for arguments over 8192, though, but
the extra precision is missing).
Note that it is such that sinf((float)M_PI) = 8.74e-8, which is the
surprising but correct result.
Performance is also surprisingly good, 1.33 times faster than the
macos vsinf SSE2 function, and 1.5 times faster than the
__vrs4_sinf of amd's ACML (which is only available in 64 bits). Not
too bad for an SSE1 function (with no special tuning) !
However the latter libraries probably have a much better handling of NaN,
Inf, denormalized and other special arguments..
On my core 1 duo, the execution of this function takes approximately 95 cycles.
From what I have observed on the experiments with Intel AMath lib, switching to an
SSE2 version would improve the perf by only 10%.
Since it is based on SSE intrinsics, it has to be compiled at -O2 to
deliver full speed.
*/
//	https://github.com/to-miz/sse_mathfun_extension/blob/master/sse_mathfun.h
__m128 inline _mmm_sin_ps(__m128 x)
{
	// any x
	__m128 xmm1, xmm2 = _mm_setzero_ps(), xmm3, sign_bit, y;
	__m128i emm0, emm2;

	sign_bit = x;
	/* take the absolute value */
	x = _mm_and_ps(x, _mm_castsi128_ps(_mm_set1_epi32(~0x80000000)));
	/* extract the sign bit (upper one) */
	sign_bit = _mm_and_ps(sign_bit, _mm_castsi128_ps(_mm_set1_epi32(0x80000000)));

	/* scale by 4/Pi */
	y = _mm_mul_ps(x, _mm_set1_ps(1.27323954473516f));

	/* store the integer part of y in mm0 */
	emm2 = _mm_cvttps_epi32(y);
	/* j=(j+1) & (~1) (see the cephes sources) */
	emm2 = _mm_add_epi32(emm2, _mm_set1_epi32(1));
	emm2 = _mm_and_si128(emm2, _mm_set1_epi32(~1));
	y = _mm_cvtepi32_ps(emm2);

	/* get the swap sign flag */
	emm0 = _mm_and_si128(emm2, _mm_set1_epi32(4));
	emm0 = _mm_slli_epi32(emm0, 29);
	/* get the polynom selection mask
	there is one polynom for 0 <= x <= Pi/4
	and another one for Pi/4<x<=Pi/2
	Both branches will be computed.
	*/
	emm2 = _mm_and_si128(emm2, _mm_set1_epi32(2));
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

	__m128 swap_sign_bit = _mm_castsi128_ps(emm0);
	__m128 poly_mask = _mm_castsi128_ps(emm2);
	sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);

	/* The magic pass: "Extended precision modular arithmetic"
	x = ((x - y * DP1) - y * DP2) - y * DP3; */
	xmm1 = _mm_set1_ps(-0.78515625f);
	xmm2 = _mm_set1_ps(-2.4187564849853515625e-4f);
	xmm3 = _mm_set1_ps(-3.77489497744594108e-8f);
	xmm1 = _mm_mul_ps(y, xmm1);
	xmm2 = _mm_mul_ps(y, xmm2);
	xmm3 = _mm_mul_ps(y, xmm3);
	x = _mm_add_ps(x, xmm1);
	x = _mm_add_ps(x, xmm2);
	x = _mm_add_ps(x, xmm3);

	/* Evaluate the first polynom  (0 <= x <= Pi/4) */
	y = _mm_set1_ps(2.443315711809948E-5f);
	__m128 z = _mm_mul_ps(x, x);

	y = _mm_mul_ps(y, z);
	y = _mm_add_ps(y, _mm_set1_ps(-1.388731625493765E-3f));
	y = _mm_mul_ps(y, z);
	y = _mm_add_ps(y, _mm_set1_ps(4.166664568298827E-2f));
	y = _mm_mul_ps(y, z);
	y = _mm_mul_ps(y, z);
	__m128 tmp = _mm_mul_ps(z, _mm_set1_ps(0.5f));
	y = _mm_sub_ps(y, tmp);
	y = _mm_add_ps(y, _mm_set1_ps(1.0f));

	/* Evaluate the second polynom  (Pi/4 <= x <= 0) */

	__m128 y2 = _mm_set1_ps(-1.9515295891E-4f);
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_add_ps(y2, _mm_set1_ps(8.3321608736E-3f));
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_add_ps(y2, _mm_set1_ps(-1.6666654611E-1f));
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_mul_ps(y2, x);
	y2 = _mm_add_ps(y2, x);

	/* select the correct result from the two polynoms */
	xmm3 = poly_mask;
	y2 = _mm_and_ps(xmm3, y2); //, xmm3);
	y = _mm_andnot_ps(xmm3, y);
	y = _mm_add_ps(y, y2);
	/* update the sign */
	y = _mm_xor_ps(y, sign_bit);
	return y;
}


/* almost the same as sin_ps */
__m128 inline _mmm_cos_ps(__m128 x)
{
	// any x
	__m128 xmm1, xmm2 = _mm_setzero_ps(), xmm3, y;
	__m128i emm0, emm2;
	/* take the absolute value */

	x = _mm_and_ps(x, _mm_castsi128_ps(_mm_set1_epi32(~0x80000000)));
	/* scale by 4/Pi */
	y = _mm_mul_ps(x, _mm_set1_ps(1.27323954473516f));

	/* store the integer part of y in mm0 */
	emm2 = _mm_cvttps_epi32(y);
	/* j=(j+1) & (~1) (see the cephes sources) */
	emm2 = _mm_add_epi32(emm2, _mm_set1_epi32(1));
	emm2 = _mm_and_si128(emm2, _mm_set1_epi32(~1));
	y = _mm_cvtepi32_ps(emm2);

	emm2 = _mm_sub_epi32(emm2, _mm_set1_epi32(2));

	/* get the swap sign flag */
	emm0 = _mm_andnot_si128(emm2, _mm_set1_epi32(4));
	emm0 = _mm_slli_epi32(emm0, 29);
	/* get the polynom selection mask */
	emm2 = _mm_and_si128(emm2, _mm_set1_epi32(2));
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

	__m128 sign_bit = _mm_castsi128_ps(emm0);
	__m128 poly_mask = _mm_castsi128_ps(emm2);

	/* The magic pass: "Extended precision modular arithmetic"
	x = ((x - y * DP1) - y * DP2) - y * DP3; */

	xmm1 = _mm_set1_ps(-0.78515625f);
	xmm2 = _mm_set1_ps(-2.4187564849853515625e-4f);
	xmm3 = _mm_set1_ps(-3.77489497744594108e-8f);

	xmm1 = _mm_mul_ps(y, xmm1);
	xmm2 = _mm_mul_ps(y, xmm2);
	xmm3 = _mm_mul_ps(y, xmm3);
	x = _mm_add_ps(x, xmm1);
	x = _mm_add_ps(x, xmm2);
	x = _mm_add_ps(x, xmm3);

	/* Evaluate the first polynom  (0 <= x <= Pi/4) */
	y = _mm_set1_ps(2.443315711809948E-5f);
	__m128 z = _mm_mul_ps(x, x);
	y = _mm_mul_ps(y, z);
	y = _mm_add_ps(y, _mm_set1_ps(-1.388731625493765E-3f));
	y = _mm_mul_ps(y, z);
	y = _mm_add_ps(y, _mm_set1_ps(4.166664568298827E-2f));
	y = _mm_mul_ps(y, z);
	y = _mm_mul_ps(y, z);
	__m128 tmp = _mm_mul_ps(z, _mm_set1_ps(0.5f));
	y = _mm_sub_ps(y, tmp);
	y = _mm_add_ps(y, _mm_set1_ps(1.0f));

	/* Evaluate the second polynom  (Pi/4 <= x <= 0) */
	__m128 y2 = _mm_set1_ps(-1.9515295891E-4f);
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_add_ps(y2, _mm_set1_ps(8.3321608736E-3f));
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_add_ps(y2, _mm_set1_ps(-1.6666654611E-1f));
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_mul_ps(y2, x);
	y2 = _mm_add_ps(y2, x);

	/* select the correct result from the two polynoms */
	xmm3 = poly_mask;
	y2 = _mm_and_ps(xmm3, y2); //, xmm3);
	y = _mm_andnot_ps(xmm3, y);
	y = _mm_add_ps(y, y2);
	/* update the sign */
	y = _mm_xor_ps(y, sign_bit);

	return y;
}



/* since sin_ps and cos_ps are almost identical, sincos_ps could replace both of them..
it is almost as fast, and gives you a free cosine with your sine */
void inline _mm_sincos_ps(__m128 x, __m128 *s, __m128 *c)
{
	__m128 xmm1, xmm2, xmm3 = _mm_setzero_ps(), sign_bit_sin, y;
	__m128i emm0, emm2, emm4;
	sign_bit_sin = x;
	/* take the absolute value */
	x = _mm_and_ps(x, _mm_castsi128_ps(_mm_set1_epi32(~0x80000000)));
	/* extract the sign bit (upper one) */
	sign_bit_sin = _mm_and_ps(sign_bit_sin, _mm_castsi128_ps(_mm_set1_epi32(0x80000000)));

	/* scale by 4/Pi */
	y = _mm_mul_ps(x, _mm_set1_ps(1.27323954473516f));

	/* store the integer part of y in emm2 */
	emm2 = _mm_cvttps_epi32(y);

	/* j=(j+1) & (~1) (see the cephes sources) */
	emm2 = _mm_add_epi32(emm2, _mm_set1_epi32(1));
	emm2 = _mm_and_si128(emm2, _mm_set1_epi32(~1));
	y = _mm_cvtepi32_ps(emm2);

	emm4 = emm2;

	/* get the swap sign flag for the sine */
	emm0 = _mm_and_si128(emm2, _mm_set1_epi32(4));
	emm0 = _mm_slli_epi32(emm0, 29);
	__m128 swap_sign_bit_sin = _mm_castsi128_ps(emm0);

	/* get the polynom selection mask for the sine*/
	emm2 = _mm_and_si128(emm2, _mm_set1_epi32(2));
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	__m128 poly_mask = _mm_castsi128_ps(emm2);

	/* The magic pass: "Extended precision modular arithmetic"
	x = ((x - y * DP1) - y * DP2) - y * DP3; */
	xmm1 = _mm_set1_ps(-0.78515625f);
	xmm2 = _mm_set1_ps(-2.4187564849853515625e-4f);
	xmm3 = _mm_set1_ps(-3.77489497744594108e-8f);
	xmm1 = _mm_mul_ps(y, xmm1);
	xmm2 = _mm_mul_ps(y, xmm2);
	xmm3 = _mm_mul_ps(y, xmm3);
	x = _mm_add_ps(x, xmm1);
	x = _mm_add_ps(x, xmm2);
	x = _mm_add_ps(x, xmm3);

	emm4 = _mm_sub_epi32(emm4, _mm_set1_epi32(2));
	emm4 = _mm_andnot_si128(emm4, _mm_set1_epi32(4));
	emm4 = _mm_slli_epi32(emm4, 29);
	__m128 sign_bit_cos = _mm_castsi128_ps(emm4);

	sign_bit_sin = _mm_xor_ps(sign_bit_sin, swap_sign_bit_sin);

	/* Evaluate the first polynom  (0 <= x <= Pi/4) */
	__m128 z = _mm_mul_ps(x, x);
	y = _mm_set1_ps(2.443315711809948E-5f);

	y = _mm_mul_ps(y, z);
	y = _mm_add_ps(y, _mm_set1_ps(-1.388731625493765E-3f));
	y = _mm_mul_ps(y, z);
	y = _mm_add_ps(y, _mm_set1_ps(4.166664568298827E-2f));
	y = _mm_mul_ps(y, z);
	y = _mm_mul_ps(y, z);
	__m128 tmp = _mm_mul_ps(z, _mm_set1_ps(0.5f));
	y = _mm_sub_ps(y, tmp);
	y = _mm_add_ps(y, _mm_set1_ps(1.0f));

	/* Evaluate the second polynom  (Pi/4 <= x <= 0) */
	__m128 y2 = _mm_set1_ps(-1.9515295891E-4f);
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_add_ps(y2, _mm_set1_ps(8.3321608736E-3f));
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_add_ps(y2, _mm_set1_ps(-1.6666654611E-1f));
	y2 = _mm_mul_ps(y2, z);
	y2 = _mm_mul_ps(y2, x);
	y2 = _mm_add_ps(y2, x);

	/* select the correct result from the two polynoms */
	xmm3 = poly_mask;
	__m128 ysin2 = _mm_and_ps(xmm3, y2);
	__m128 ysin1 = _mm_andnot_ps(xmm3, y);
	y2 = _mm_sub_ps(y2, ysin2);
	y = _mm_sub_ps(y, ysin1);

	xmm1 = _mm_add_ps(ysin1, ysin2);
	xmm2 = _mm_add_ps(y, y2);

	/* update the sign */
	*s = _mm_xor_ps(xmm1, sign_bit_sin);
	*c = _mm_xor_ps(xmm2, sign_bit_cos);
}



//	取余运算，使用公式：c = a - int(a / b) * b;
inline __m128 _mm_mod_ps(__m128 a, __m128 b)		//	和本代码的TM_ModF对应，和fmodf相比结果有所不同，主要是针对符号的不同
{
	__m128 t = _mm_sub_ps(a, _mm_mul_ps(_mm_cvtepi32_ps(_mm_cvttps_epi32(_mm_div_ps(a, b))), b));
	t = _mm_blendv_ps(t, _mm_add_ps(t, b), _mm_cmple_ps(a, _mm_setzero_ps()));
	return t;
}


//	32位字节数据的查表
inline __m128i _mm_table32_epi8(__m128i TableL, __m128i TableH, __m128i Src)
{
	__m128i L = _mm_shuffle_epi8(TableL, Src);
	__m128i H = _mm_shuffle_epi8(TableH, Src);
	return _mm_blendv_epi8(L, H, _mm_cmpgt_epi8(Src, _mm_set1_epi8(15)));
}


inline __m128i _mm_atan2_epi32(__m128 y, __m128 x)
{
	__m128 eps = _mm_set1_ps((float)2.2204460492503131e-016f);
	__m128 ax = _mm_abs_ps(x);
	__m128 ay = _mm_abs_ps(y);
	__m128 c = _mm_div_ps(ay, _mm_add_ps(ax, eps));
	__m128 aa = _mm_setzero_ps();

	__m128 mask1 = _mm_cmple_ps(c, _mm_set1_ps(0.414213562373095f));
	__m128 mask2 = _mm_cmple_ps(c, _mm_set1_ps(1.0f));

	__m128 mask = _mm_andnot_ps(mask1, mask2);
	aa = _mm_blendv_ps(aa, _mm_set1_ps(1.0f), mask);
	//aa = _mm_xor_ps(aa, _mm_and_ps(_mm_xor_ps(aa, _mm_set1_ps(1.0f)), mask));		这样写要稍微慢一点

	mask1 = _mm_cmple_ps(c, _mm_set1_ps(2.41421356237309f));
	mask = _mm_andnot_ps(mask2, mask1);
	aa = _mm_blendv_ps(aa, _mm_set1_ps(2.0f), mask);

	mask = _mm_cmpgt_ps(c, _mm_set1_ps(2.41421356237309f));
	aa = _mm_blendv_ps(aa, _mm_set1_ps(3.0f), mask);

	mask = _mm_cmple_ps(x, _mm_setzero_ps());
	aa = _mm_blendv_ps(aa, _mm_sub_ps(_mm_set1_ps(7.0f), aa), mask);

	mask = _mm_cmple_ps(y, _mm_setzero_ps());
	aa = _mm_blendv_ps(aa, _mm_sub_ps(_mm_set1_ps(15.0f), aa), mask);

	return _mm_cvttps_epi32(aa);
}

inline __m128 _mm_fatan2_ps(__m128 y, __m128 x)
{
	#define Atan2_P1		57.2836237138097f
	#define Atan2_P3		-18.6674461046136f
	#define Atan2_P5		8.91400013312981f
	#define Atan2_P7		-2.53972455324809f
	__m128 eps = _mm_set1_ps((float)TM_Epslion), absmask = _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff));
	__m128 _90 = _mm_set1_ps(90.f), _180 = _mm_set1_ps(180.f), _360 = _mm_set1_ps(360.f);
	__m128 z = _mm_setzero_ps();
	__m128 p1 = _mm_set1_ps(Atan2_P1), p3 = _mm_set1_ps(Atan2_P3);
	__m128 p5 = _mm_set1_ps(Atan2_P5), p7 = _mm_set1_ps(Atan2_P7);

	__m128 ax = _mm_and_ps(x, absmask), ay = _mm_and_ps(y, absmask);
	__m128 mask = _mm_cmplt_ps(ax, ay);
	__m128 tmin = _mm_min_ps(ax, ay), tmax = _mm_max_ps(ax, ay);
	__m128 c = _mm_div_ps(tmin, _mm_add_ps(tmax, eps));
	__m128 c2 = _mm_mul_ps(c, c);
	__m128 a = _mm_mul_ps(c2, p7);
	a = _mm_mul_ps(_mm_add_ps(a, p5), c2);
	a = _mm_mul_ps(_mm_add_ps(a, p3), c2);
	a = _mm_mul_ps(_mm_add_ps(a, p1), c);

	__m128 b = _mm_sub_ps(_90, a);
	a = _mm_xor_ps(a, _mm_and_ps(_mm_xor_ps(a, b), mask));

	b = _mm_sub_ps(_180, a);
	mask = _mm_cmplt_ps(x, z);
	a = _mm_xor_ps(a, _mm_and_ps(_mm_xor_ps(a, b), mask));

	b = _mm_sub_ps(_360, a);
	mask = _mm_cmplt_ps(y, z);

	return _mm_xor_ps(a, _mm_and_ps(_mm_xor_ps(a, b), mask));

}

inline void TM_Transpose_Matrix2X2D_Swap(double *Src, double *Dest, int SrcL, int DstL)
{
	__m128d S0 = _mm_loadu_pd(Src);
	__m128d S1 = _mm_loadu_pd((Src + SrcL));
	__m128d D0 = _mm_loadu_pd(Dest);
	__m128d D1 = _mm_loadu_pd((Dest + DstL));
	_mm_storeu_pd(Dest, _mm_unpacklo_pd(S0, S1));
	_mm_storeu_pd(Dest + DstL, _mm_unpackhi_pd(S0, S1));
	_mm_storeu_pd(Src, _mm_unpacklo_pd(D0, D1));
	_mm_storeu_pd(Src + SrcL, _mm_unpackhi_pd(D0, D1));
}

inline int TM_InPlaceTransposeD(double *Src, int Length)
{
	if (Src == NULL)				return TM_STATUS_NULLREFRENCE;
	if (Length < 0)					return TM_STATUS_INVALIDPARAMETER;

	int Block = Length / 2;
	for (int Y = 0; Y < Block * 2; Y += 2)
	{
		double *LinePS = Src + Y * Length;
		double *LinePD = Src + Y;
		for (int X = Y; X < Block * 2; X += 2)
		{
			TM_Transpose_Matrix2X2D_Swap(LinePS + X, LinePD + X * Length, Length, Length);
		}
	}
	for (int Y = 0; Y < Block * 2; Y++)
	{
		double *LinePS = Src + Y * Length;
		double *LinePD = Src + Y;
		for (int X = Block * 2; X < Length; X++)
		{
			TM_SwapD(LinePS[X], LinePD[X * Length]);
		}
	}
	return TM_STATUS_OK;
	//	右下角最后一个点是不不需要做转置的
}

#pragma endregion