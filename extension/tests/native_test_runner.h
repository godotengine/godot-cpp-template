#pragma once

#ifndef NATIVE_TEST_RUNNER_H
#define NATIVE_TEST_RUNNER_H

#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/variant/dictionary.hpp>

using namespace godot;

/**
 * Test-only class (compiled solely when EXTENSION_NATIVE_TESTS is ON) that runs every native c++ test case under
 * extension/tests from inside the Godot process.
 */
class NativeTestRunner : public RefCounted {
	GDCLASS(NativeTestRunner, RefCounted)

protected:
	static void _bind_methods();

public:
	/**
	 * Runs every registered doctest case.
	 *
	 * @return {"passed": int, "failed": int, "cases": [{"name": String, "passed": bool, "failures": PackedStringArray}]}
	 */
	Dictionary runAll();
};

#endif
