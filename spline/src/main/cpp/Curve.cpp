#include "Curve.h"
#include <cmath>

Curve::Curve()
: _steps(100)
{

}

Curve::~Curve()
{
}

void Curve::clear()
{
	_nodes.clear();
	_way_points.clear();
	_distances.clear();
}

void Curve::add_way_point(const Vector& point)
{
	_way_points.push_back(point);
	_on_way_point_added();
}

void Curve::add_node(const Vector& node)
{
	_nodes.push_back(node);

	if(_nodes.size()==1)
	{
		_distances.push_back(0);
	}
	else
	{
		int new_node_index=static_cast<int>(_nodes.size()) - 1;

		double segment_distance=(_nodes[new_node_index] - _nodes[new_node_index-1]).length();
		_distances.push_back(segment_distance + _distances[new_node_index-1]);
	}
}

void Curve::append_cubic_segment(const Vector& c0, const Vector& c1, const Vector& c2, const Vector& c3)
{
	if(_steps < 0)
	{
		return;
	}
	if(_steps == 0)
	{
		double nan_val = 0.0 / 0.0;
		add_node(Vector(nan_val, nan_val, nan_val));
		return;
	}

	const size_t count = static_cast<size_t>(_steps) + 1;
	const size_t old_size = _nodes.size();
	const size_t needed = old_size + count;
	if(needed > _nodes.capacity())
	{
		const size_t cap = _nodes.capacity();
		const size_t grown = (cap <= (_nodes.max_size() / 2)) ? (cap * 2) : needed;
		const size_t target = (grown > needed) ? grown : needed;
		_nodes.reserve(target);
		_distances.reserve(target);
	}

	const double c0x = c0.x, c1x = c1.x, c2x = c2.x, c3x = c3.x;
	const double c0y = c0.y, c1y = c1.y, c2y = c2.y, c3y = c3.y;
	const double c0z = c0.z, c1z = c1.z, c2z = c2.z, c3z = c3.z;

	double prev_x = c0x;
	double prev_y = c0y;
	double prev_z = c0z;
	double cum_dist = 0.0;

	_nodes.push_back(Vector(c0x, c0y, c0z));
	if(old_size == 0)
	{
		_distances.push_back(0.0);
	}
	else
	{
		const Vector& last = _nodes[old_size - 1];
		const double dx = c0x - last.x;
		const double dy = c0y - last.y;
		const double dz = c0z - last.z;
		cum_dist = _distances[old_size - 1] + std::sqrt((dx * dx + dy * dy) + dz * dz);
		_distances.push_back(cum_dist);
	}

	const double inv_steps = 1.0 / static_cast<double>(_steps);
	for(int i = 1; i < _steps; ++i)
	{
		const double u = static_cast<double>(i) * inv_steps;
		const double x = ((c3x * u + c2x) * u + c1x) * u + c0x;
		const double y = ((c3y * u + c2y) * u + c1y) * u + c0y;
		const double z = ((c3z * u + c2z) * u + c1z) * u + c0z;
		_nodes.push_back(Vector(x, y, z));

		const double dx = x - prev_x;
		const double dy = y - prev_y;
		const double dz = z - prev_z;
		cum_dist += std::sqrt((dx * dx + dy * dy) + dz * dz);
		_distances.push_back(cum_dist);

		prev_x = x;
		prev_y = y;
		prev_z = z;
	}

	{
		const double x = ((c3x + c2x) + c1x) + c0x;
		const double y = ((c3y + c2y) + c1y) + c0y;
		const double z = ((c3z + c2z) + c1z) + c0z;
		_nodes.push_back(Vector(x, y, z));

		const double dx = x - prev_x;
		const double dy = y - prev_y;
		const double dz = z - prev_z;
		cum_dist += std::sqrt((dx * dx + dy * dy) + dz * dz);
		_distances.push_back(cum_dist);
	}
}
