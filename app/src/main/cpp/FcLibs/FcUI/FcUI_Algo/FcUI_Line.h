#ifndef _FCUI_LINE_H_
#define _FCUI_LINE_H_

//#include "FcUI_Setting.h"
#include "FcMath.h"
#include "FcUI/FcUI_Setting.h"

FCUIDEF bool FcUI_Line_properIntersection(FcVec2i32_t p0, FcVec2i32_t p1, FcVec2i32_t p2, FcVec2i32_t p3);


FCUIDEF bool FcUI_Line_properIntersection(FcVec2i32_t p0, FcVec2i32_t p1, FcVec2i32_t p2, FcVec2i32_t p3) {
	//int64_t a, b, c, d;
	//a = FcVec2i32_cross(FcVec2i32_sub(p3, p2), FcVec2i32_sub(p0, p2));
	//b = FcVec2i32_cross(FcVec2i32_sub(p3, p2), FcVec2i32_sub(p1, p2));
	//c = FcVec2i32_cross(FcVec2i32_sub(p1, p0), FcVec2i32_sub(p2, p0));
	//d = FcVec2i32_cross(FcVec2i32_sub(p1, p0), FcVec2i32_sub(p3, p0));
	return ((int64_t)FcVec2i32_cross(FcVec2i32_sub(p3, p2), FcVec2i32_sub(p0, p2)) * 
			FcVec2i32_cross(FcVec2i32_sub(p3, p2), FcVec2i32_sub(p1, p2)) < 0 &&
			(int64_t)FcVec2i32_cross(FcVec2i32_sub(p1, p0), FcVec2i32_sub(p2, p0)) * 
			FcVec2i32_cross(FcVec2i32_sub(p1, p0), FcVec2i32_sub(p3, p0)) < 0);
}



#endif 