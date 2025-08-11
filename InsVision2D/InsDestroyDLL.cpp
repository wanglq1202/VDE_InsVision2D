#include "pch.h"
#include "InsMath.h"



extern "C" CoreDLL_API void DestroyIntPointer(int *pointer) {
	if (pointer != NULL)
		delete pointer;
	pointer = nullptr;
}

extern "C" CoreDLL_API void DestroyDoublePointer(double *pointer) {
	if (pointer != NULL)
		delete pointer;
	pointer = nullptr;
}


extern "C" CoreDLL_API void DestroyccInsImagePointer(ccInsImage* image) {
	if (image != NULL)
	{
		if (image->data != NULL)
		{
			delete image->data;
			image->data = NULL;
		}
		delete image;
		image = NULL;
	}
}

extern "C" CoreDLL_API void DestroyFloatPointer(float *pointer) {
	if (pointer != NULL)
		delete pointer;
	pointer = nullptr;
}



extern "C" CoreDLL_API void DestroyUcharPointer(uchar *pointer) {
	if (pointer != NULL)
		delete pointer;
	pointer = nullptr;
}



extern "C" CoreDLL_API void DestroyccInsPointPointer(ccInsPoint *pointer) {
	if (pointer != NULL)
		delete pointer;
	pointer = nullptr;
}