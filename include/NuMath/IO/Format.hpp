// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Algebra/Vector/Vector2.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Algebra/Vector/Vector4.hpp>
#include <NuMath/Algebra/Quaternion/Quaternion.hpp>
#include <NuMath/Algebra/Transform/Transform.hpp>
#include <NuMath/Algebra/Matrix/Matrix2x2.hpp>
#include <NuMath/Algebra/Matrix/Matrix3x3.hpp>
#include <NuMath/Algebra/Matrix/Matrix4x4.hpp>
#include <NuMath/Algebra/Color/Color.hpp>
#include <NuMath/Geometry/Primitives/AABB.hpp>
#include <NuMath/Geometry/Primitives/Ray.hpp>

#include <format>
#include <ostream>
#include <string>

namespace NuMath
{
	// =============================================
	// ToString
	// =============================================

	/// Formats a 2D vector as "Vector2(x, y)".
	[[nodiscard]] inline std::string ToString(const Vector2& vec)
	{
		return std::format("Vector2({:.3f}, {:.3f})", vec.X(), vec.Y());
	}

	/// Formats a 3D vector as "Vector3(x, y, z)".
	[[nodiscard]] inline std::string ToString(const Vector3& vec)
	{
		return std::format("Vector3({:.3f}, {:.3f}, {:.3f})", vec.X(), vec.Y(), vec.Z());
	}

	/// Formats a 4D vector as "Vector4(x, y, z, w)".
	[[nodiscard]] inline std::string ToString(const Vector4& vec)
	{
		return std::format("Vector4({:.3f}, {:.3f}, {:.3f}, {:.3f})", vec.X(), vec.Y(), vec.Z(), vec.W());
	}

	/// Formats a quaternion as "Quaternion(x, y, z, w)".
	[[nodiscard]] inline std::string ToString(const Quaternion& quat)
	{
		return std::format("Quaternion({:.3f}, {:.3f}, {:.3f}, {:.3f})", quat.X(), quat.Y(), quat.Z(), quat.W());
	}

	/// Formats a 3D transform (position, rotation, scale).
	[[nodiscard]] inline std::string ToString(const Transform& transform)
	{
		return std::format(
			"Transform(Pos: {}, Rot: {}, Scale: {})",
			ToString(transform.GetPosition()),
			ToString(transform.GetRotation()),
			ToString(transform.GetScale())
		);
	}

	/// Formats a 2x2 matrix as a 2-row grid.
	[[nodiscard]] inline std::string ToString(const Matrix2x2& mat)
	{
		return std::format(
			"Matrix2x2(\n"
			"  [{:8.3f}, {:8.3f}]\n"
			"  [{:8.3f}, {:8.3f}]\n"
			")",
			mat(0, 0), mat(0, 1),
			mat(1, 0), mat(1, 1)
		);
	}

	/// Formats a 3x3 matrix as a 3-row grid.
	[[nodiscard]] inline std::string ToString(const Matrix3x3& mat)
	{
		return std::format(
			"Matrix3x3(\n"
			"  [{:8.3f}, {:8.3f}, {:8.3f}]\n"
			"  [{:8.3f}, {:8.3f}, {:8.3f}]\n"
			"  [{:8.3f}, {:8.3f}, {:8.3f}]\n"
			")",
			mat(0, 0), mat(0, 1), mat(0, 2),
			mat(1, 0), mat(1, 1), mat(1, 2),
			mat(2, 0), mat(2, 1), mat(2, 2)
		);
	}

	/// Formats a 4x4 matrix as a 4-row grid.
	[[nodiscard]] inline std::string ToString(const Matrix4x4& mat)
	{
		return std::format(
			"Matrix4x4(\n"
			"  [{:8.3f}, {:8.3f}, {:8.3f}, {:8.3f}]\n"
			"  [{:8.3f}, {:8.3f}, {:8.3f}, {:8.3f}]\n"
			"  [{:8.3f}, {:8.3f}, {:8.3f}, {:8.3f}]\n"
			"  [{:8.3f}, {:8.3f}, {:8.3f}, {:8.3f}]\n"
			")",
			mat(0, 0), mat(0, 1), mat(0, 2), mat(0, 3),
			mat(1, 0), mat(1, 1), mat(1, 2), mat(1, 3),
			mat(2, 0), mat(2, 1), mat(2, 2), mat(2, 3),
			mat(3, 0), mat(3, 1), mat(3, 2), mat(3, 3)
		);
	}

	/// Formats an RGBA color as "Color(r, g, b, a)".
	[[nodiscard]] inline std::string ToString(const Color& color)
	{
		return std::format("Color({:.3f}, {:.3f}, {:.3f}, {:.3f})", color.R(), color.G(), color.B(), color.A());
	}

	/// Formats a 3D ray as "Ray(origin=..., dir=...)".
	[[nodiscard]] inline std::string ToString(const Ray& ray)
	{
		return std::format("Ray(origin={}, dir={})", ToString(ray.Origin()), ToString(ray.Direction()));
	}

	/// Formats an AABB as "AABB(min=..., max=...)".
	[[nodiscard]] inline std::string ToString(const AABB& box)
	{
		return std::format("AABB(min={}, max={})", ToString(box.Min()), ToString(box.Max()));
	}

	// =============================================
	// Stream operators (ADL)
	// =============================================

	/// Writes a formatted 2D vector to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Vector2& vec) { return os << ToString(vec); }

	/// Writes a formatted 3D vector to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Vector3& vec) { return os << ToString(vec); }

	/// Writes a formatted 4D vector to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Vector4& vec) { return os << ToString(vec); }

	/// Writes a formatted quaternion to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Quaternion& quat) { return os << ToString(quat); }

	/// Writes a formatted 2x2 matrix to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Matrix2x2& mat) { return os << ToString(mat); }

	/// Writes a formatted 3x3 matrix to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Matrix3x3& mat) { return os << ToString(mat); }

	/// Writes a formatted 4x4 matrix to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Matrix4x4& mat) { return os << ToString(mat); }

	/// Writes a formatted 3D transform to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Transform& transform) { return os << ToString(transform); }

	/// Writes a formatted RGBA color to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Color& color) { return os << ToString(color); }

	/// Writes a formatted 3D ray to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const Ray& ray) { return os << ToString(ray); }

	/// Writes a formatted AABB to an output stream.
	inline std::ostream& operator<<(std::ostream& os, const AABB& box) { return os << ToString(box); }

} // namespace NuMath

namespace NuMath::Detail
{
	template <typename T>
	struct BasicFormatter
	{
		constexpr auto parse(std::format_parse_context& ctx)
		{
			return ctx.begin();
		}

		auto format(const T& value, std::format_context& ctx) const
		{
			return std::format_to(ctx.out(), "{}", NuMath::ToString(value));
		}
	};

} // namespace NuMath::Detail

/// std::formatter specialization for NuMath::Vector2.
template <> struct std::formatter<NuMath::Vector2>    : NuMath::Detail::BasicFormatter<NuMath::Vector2> {};
/// std::formatter specialization for NuMath::Vector3.
template <> struct std::formatter<NuMath::Vector3>    : NuMath::Detail::BasicFormatter<NuMath::Vector3> {};
/// std::formatter specialization for NuMath::Vector4.
template <> struct std::formatter<NuMath::Vector4>    : NuMath::Detail::BasicFormatter<NuMath::Vector4> {};
/// std::formatter specialization for NuMath::Quaternion.
template <> struct std::formatter<NuMath::Quaternion> : NuMath::Detail::BasicFormatter<NuMath::Quaternion> {};
/// std::formatter specialization for NuMath::Matrix2x2.
template <> struct std::formatter<NuMath::Matrix2x2>  : NuMath::Detail::BasicFormatter<NuMath::Matrix2x2> {};
/// std::formatter specialization for NuMath::Matrix3x3.
template <> struct std::formatter<NuMath::Matrix3x3>  : NuMath::Detail::BasicFormatter<NuMath::Matrix3x3> {};
/// std::formatter specialization for NuMath::Matrix4x4.
template <> struct std::formatter<NuMath::Matrix4x4>  : NuMath::Detail::BasicFormatter<NuMath::Matrix4x4> {};
/// std::formatter specialization for NuMath::Transform.
template <> struct std::formatter<NuMath::Transform>  : NuMath::Detail::BasicFormatter<NuMath::Transform> {};
/// std::formatter specialization for NuMath::Color.
template <> struct std::formatter<NuMath::Color>      : NuMath::Detail::BasicFormatter<NuMath::Color> {};
/// std::formatter specialization for NuMath::Ray.
template <> struct std::formatter<NuMath::Ray>        : NuMath::Detail::BasicFormatter<NuMath::Ray> {};
/// std::formatter specialization for NuMath::AABB.
template <> struct std::formatter<NuMath::AABB>       : NuMath::Detail::BasicFormatter<NuMath::AABB> {};
