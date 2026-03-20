#pragma once

namespace glsl {
	template<typename T>
	inline T clamp(T x, T lo, T hi)
	{
		return (x < lo) ? lo : (x > hi) ? hi : x;
	}

	template <int L>
	inline float maxComponent(const glsl::vec<L>& v)
	{
		if constexpr (L == 2 || L == 3) {
			if constexpr (L == 2) 
				return fmaxf(v.x, v.y);
			else if constexpr (L == 3)
				return fmaxf(fmaxf(v.x, v.y), v.w);
		} else if constexpr (L == 4) {
			#ifdef SSE4_1
				__m128 t1 = _mm_max_ps(v.m, _mm_shuffle_ps(v.m, v.m, _MM_SHUFFLE(2,3,0,1)));
				__m128 t2 = _mm_max_ps(t1, _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1,0,3,2)));
				return _mm_cvtss_f32(t2); // верхний float содержит максимум
			#else
				return fmaxf(fmaxf(v.x, v.y), fmaxf(v.z, v.w));
			#endif
		}
	}
}