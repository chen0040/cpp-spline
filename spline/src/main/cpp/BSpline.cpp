#include "BSpline.h"
#include <iostream>

BSpline::BSpline()
: Curve()
{

}

BSpline::~BSpline()
{
}

void BSpline::_on_way_point_added()
{
	if(_way_points.size() < 4)
	{
		return;
	}

	int new_control_point_index=static_cast<int>(_way_points.size()) - 1;
	int pt=new_control_point_index - 3;

	const Vector& P0 = _way_points[pt];
	const Vector& P1 = _way_points[pt + 1];
	const Vector& P2 = _way_points[pt + 2];
	const Vector& P3 = _way_points[pt + 3];
	const double inv6 = 1.0 / 6.0;

	const Vector c3(
		(-P0.x + 3.0 * P1.x - 3.0 * P2.x + P3.x) * inv6,
		(-P0.y + 3.0 * P1.y - 3.0 * P2.y + P3.y) * inv6,
		(-P0.z + 3.0 * P1.z - 3.0 * P2.z + P3.z) * inv6);
	const Vector c2(
		(3.0 * P0.x - 6.0 * P1.x + 3.0 * P2.x) * inv6,
		(3.0 * P0.y - 6.0 * P1.y + 3.0 * P2.y) * inv6,
		(3.0 * P0.z - 6.0 * P1.z + 3.0 * P2.z) * inv6);
	const Vector c1(
		(-3.0 * P0.x + 3.0 * P2.x) * inv6,
		(-3.0 * P0.y + 3.0 * P2.y) * inv6,
		(-3.0 * P0.z + 3.0 * P2.z) * inv6);
	const Vector c0(
		(P0.x + 4.0 * P1.x + P2.x) * inv6,
		(P0.y + 4.0 * P1.y + P2.y) * inv6,
		(P0.z + 4.0 * P1.z + P2.z) * inv6);

	append_cubic_segment(c0, c1, c2, c3);
}

Vector BSpline::interpolate(double u, const Vector& P0, const Vector& P1, const Vector& P2, const Vector& P3)
{
	const double om = 1.0 - u;
	const double u2 = u * u;
	const double u3 = u2 * u;
	const double inv6 = 1.0 / 6.0;
	const double b0 = (om * om * om) * inv6;
	const double b1 = (3.0 * u3 - 6.0 * u2 + 4.0) * inv6;
	const double b2 = (-3.0 * u3 + 3.0 * u2 + 3.0 * u + 1.0) * inv6;
	const double b3 = u3 * inv6;

	return Vector(
		b0 * P0.x + b1 * P1.x + b2 * P2.x + b3 * P3.x,
		b0 * P0.y + b1 * P1.y + b2 * P2.y + b3 * P3.y,
		b0 * P0.z + b1 * P1.z + b2 * P2.z + b3 * P3.z);
}

