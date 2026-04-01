#pragma once

#include <vector>
#include "GLSL/glsl.hpp"
#include "ray.hpp"
#include "logger.hpp"

struct AABB {
	glsl::vec4 min;
	glsl::vec4 max;
	std::vector<glsl::vec4> verteces_w;

	AABB() {}

	AABB(const glsl::vec4& mi, const glsl::vec4& ma)
		: min(mi), max(ma) {}

	void reset() {
		min = glsl::vec4( FLT_MAX,  FLT_MAX,  FLT_MAX, 1.0f);
		max = glsl::vec4(-FLT_MAX, -FLT_MAX, -FLT_MAX, 1.0f);
	}

	glsl::vec4 center() const {
		return (min + max) * 0.5f;
	}

	glsl::vec4 size() const {
		return max - min;
	}

	void expand(const AABB& other) {
		min = min.min(other.min);
		max = max.max(other.max);
	}

	// Расширение AABB одной вершиной
	void expand(const glsl::vec4& v) {
		min = min.min(v);
		max = max.max(v);
	}

	// Пересечение луча с AABB по алгоритму "slab method"
	// bool intersect(const Ray& ray, float& tmin, float& tmax) const {
	bool intersect(const Ray& ray) const {
		float tmin = 0.f;
		float tmax = FLT_MAX;

		#ifdef SSE4_1
			// __m128 invDir = _mm_div_ps(_mm_set1_ps(1.0f), ray.direction.m);
			// invDir = _mm_blend_ps(invDir, _mm_setzero_ps(), 0b1000);
			// // Logger::log(INFO, "invDir", invDir);

			// __m128 t0 = _mm_mul_ps(_mm_sub_ps(min.m, ray.origin.m), invDir);
			// __m128 t1 = _mm_mul_ps(_mm_sub_ps(max.m, ray.origin.m), invDir);
			// // Logger::log(INFO, "t0", t0);
			// // Logger::log(INFO, "t1", t1);

			// // swap if invDir < 0
			// __m128 mask = _mm_cmplt_ps(invDir, _mm_setzero_ps());
			// __m128 tminVec = _mm_blendv_ps(t0, t1, mask);
			// __m128 inf = _mm_set_ps(-std::numeric_limits<float>::infinity(), 0, 0, 0);
			// tminVec = _mm_blend_ps(tminVec, inf, 0b1000);
			// __m128 tmaxVec = _mm_blendv_ps(t1, t0, mask);
			// inf = _mm_set_ps(std::numeric_limits<float>::infinity(), 0, 0, 0);
			// tmaxVec = _mm_blend_ps(tmaxVec, inf, 0b1000);
			// // Logger::log(INFO, "mask", mask);
			// // Logger::log(INFO, "tminVec", tminVec);
			// // Logger::log(INFO, "tmaxVec", tmaxVec);

			// // horizontal max for tmin
			// __m128 tmp1 = _mm_max_ps(tminVec, _mm_movehl_ps(tminVec, tminVec));
			// // Logger::log(INFO, "tmp1", tmp1);
			// tmp1 = _mm_max_ss(tmp1, _mm_shuffle_ps(tmp1, tmp1, 1));
			// // Logger::log(INFO, "tmp1", tmp1);
			// float tminBox = _mm_cvtss_f32(tmp1);
			// // Logger::log(INFO, "tminBox", tminBox);

			// // horizontal min for tmax
			// __m128 tmp2 = _mm_min_ps(tmaxVec, _mm_movehl_ps(tmaxVec, tmaxVec));
			// // Logger::log(INFO, "tmp2", tmp2);
			// tmp2 = _mm_min_ss(tmp2, _mm_shuffle_ps(tmp2, tmp2, 1));
			// // Logger::log(INFO, "tmp2", tmp2);
			// float tmaxBox = _mm_cvtss_f32(tmp2);
			// // Logger::log(INFO, "tmaxBox", tmaxBox);

			// tmin = std::max(tmin, tminBox);
			// tmax = std::min(tmax, tmaxBox);

			// return tmax > tmin;
			for (int i = 0; i < 3; ++i)
			{
				float d = ray.direction[i];
				float o = ray.origin[i];

				if (fabs(d) < 1e-8f)
				{
					if (o < min[i] || o > max[i])
						return false;
				}
			}
			__m128 origin = ray.origin.m;
			__m128 dir    = ray.direction.m;
			__m128 minB   = min.m;
			__m128 maxB   = max.m;

			// invDir = 1 / dir (как у тебя)
			__m128 invDir = _mm_div_ps(_mm_set1_ps(1.0f), dir);

			// t0 / t1
			__m128 t0 = _mm_mul_ps(_mm_sub_ps(minB, origin), invDir);
			__m128 t1 = _mm_mul_ps(_mm_sub_ps(maxB, origin), invDir);

			// mask по знаку dir (как в scalar версии!)
			__m128 mask = _mm_cmplt_ps(dir, _mm_setzero_ps());

			__m128 tminVec = _mm_blendv_ps(t0, t1, mask);
			__m128 tmaxVec = _mm_blendv_ps(t1, t0, mask);

			// horizontal reduction (xyz only)
			float tminArr[4];
			float tmaxArr[4];

			_mm_storeu_ps(tminArr, tminVec);
			_mm_storeu_ps(tmaxArr, tmaxVec);

			float tminBox = std::max(tminArr[0], std::max(tminArr[1], tminArr[2]));
			float tmaxBox = std::min(tmaxArr[0], std::min(tmaxArr[1], tmaxArr[2]));

			tmin = std::max(tmin, tminBox);
			tmax = std::min(tmax, tmaxBox);

			return tmax >= tmin;
		#else
			// for (int i = 0; i < 3; ++i)
			// {
			// 	float invD = 1.f / ray.direction[i];
			// 	float t0 = (min[i] - ray.origin[i]) * invD;
			// 	float t1 = (max[i] - ray.origin[i]) * invD;

			// 	if (invD < 0.f)
			// 		std::swap(t0, t1);

			// 	if (t0 > tmin) tmin = t0;
			// 	if (t1 < tmax) tmax = t1;
			// 	if (tmax <= tmin) return false;
			// }
			// return true;
			for (int i = 0; i < 3; ++i)
			{
				float d = ray.direction[i];
				float o = ray.origin[i];

				if (fabs(d) < 1e-8f)
				{
					if (o < min[i] || o > max[i])
						return false;
					continue;
				}

				float invD = 1.0f / d;
				float t0 = (min[i] - o) * invD;
				float t1 = (max[i] - o) * invD;

				if (invD < 0.0f)
					std::swap(t0, t1);

				if (t0 > tmin) tmin = t0;
				if (t1 < tmax) tmax = t1;

				if (tmax <= tmin)
					return false;
			}
			return true;
		#endif
	}
};
