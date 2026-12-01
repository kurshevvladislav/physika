#pragma once

namespace config {

	inline constexpr unsigned int kWindowWidth = 1280u;
	inline constexpr unsigned int kWindowHeight = 720u;

	inline constexpr float kFixedDt = 1.0f / 60.0f;

	inline constexpr float kFastDt = 1.0f / 240.0f;

	inline constexpr double kMaxFrameTime = 0.25;

	inline constexpr float kGridStep = 40.0f;

	inline constexpr float kGravity = 300.0f;

	inline constexpr float kDensity = 0.001f;

	inline constexpr float kRestitution = 0.5f;

	inline constexpr int kSolverIterations = 8;

	inline constexpr float kBulletSpeed = 2000.0f;

	inline constexpr int kCCDIterations = 4;

	inline constexpr float kCCDEpsilon = 0.0001f;
	inline constexpr float kCCDPushOut = 0.001f;

}  // namespace config