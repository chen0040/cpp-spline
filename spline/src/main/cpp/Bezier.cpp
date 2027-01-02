#include "Bezier.h"
#include <iostream>

Bezier::Bezier()
: Curve()
{

}

Bezier::~Bezier()
{
}

void Bezier::_on_way_point_added()
{
	if(_way_points.size() < 4)
	{
		return;
	}

	int new_control_point_index=static_cast<int>(_way_points.size()) - 1;
	Vector p0, p1, p2, p3;

	if(new_control_point_index == 3)
	{
		p0 = _way_points[0];
		p1 = _way_points[1];
		p2 = _way_points[2];
		p3 = _way_points[3];
	}
	else
	{
		if(new_control_point_index % 2 == 0)
		{
			return;
		}

		int pt=new_control_point_index - 2;
		p0 = _way_points[pt];
		p1 = Vector(
			2.0 * _way_points[pt].x - _way_points[pt - 1].x,
			2.0 * _way_points[pt].y - _way_points[pt - 1].y,
			2.0 * _way_points[pt].z - _way_points[pt - 1].z);
		p2 = _way_points[pt + 1];
		p3 = _way_points[pt + 2];
	}

	const Vector c3(
		-p0.x + 3.0 * p1.x - 3.0 * p2.x + p3.x,
		-p0.y + 3.0 * p1.y - 3.0 * p2.y + p3.y,
		-p0.z + 3.0 * p1.z - 3.0 * p2.z + p3.z);
	const Vector c2(
		3.0 * p0.x - 6.0 * p1.x + 3.0 * p2.x,
		3.0 * p0.y - 6.0 * p1.y + 3.0 * p2.y,
		3.0 * p0.z - 6.0 * p1.z + 3.0 * p2.z);
	const Vector c1(
		-3.0 * p0.x + 3.0 * p1.x,
		-3.0 * p0.y + 3.0 * p1.y,
		-3.0 * p0.z + 3.0 * p1.z);

	append_cubic_segment(p0, c1, c2, c3);
}

Vector Bezier::interpolate(double u, const Vector& P0, const Vector& P1, const Vector& P2, const Vector& P3)
{
	const double om = 1.0 - u;
	const double om2 = om * om;
	const double u2 = u * u;
	const double b0 = om2 * om;
	const double b1 = 3.0 * u * om2;
	const double b2 = 3.0 * u2 * om;
	const double b3 = u2 * u;

	return Vector(
		b0 * P0.x + b1 * P1.x + b2 * P2.x + b3 * P3.x,
		b0 * P0.y + b1 * P1.y + b2 * P2.y + b3 * P3.y,
		b0 * P0.z + b1 * P1.z + b2 * P2.z + b3 * P3.z);
}

