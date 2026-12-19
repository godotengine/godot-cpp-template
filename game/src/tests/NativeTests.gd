class_name NativeTests
extends GdUnitTestSuite

#
# Runs every native C++ (doctest) case from extension/tests inside Godot and asserts each one passed. NativeTestRunner
# only exists in a build made with -DEXTENSION_NATIVE_TESTS=ON; without it this suite skips.
#
func test_native_cpp_cases_all_pass():
	if not ClassDB.class_exists("NativeTestRunner"):
		push_warning("NativeTestRunner not built (EXTENSION_NATIVE_TESTS=OFF) - skipping native tests")
		return

	var runner: RefCounted = ClassDB.instantiate("NativeTestRunner")
	var result: Dictionary = runner.call("run_all")

	# The count guards against a build that silently registered zero cases.
	assert_int(result["passed"] + result["failed"]).is_greater(0)

	# One line per failing case, naming the C++ test and the failed expression with file:line.
	var failures: Array[String] = []
	for entry: Dictionary in result["cases"]:
		if not entry["passed"]:
			failures.append("%s -> %s" % [entry["name"], "; ".join(entry["failures"])])
	assert_array(failures).is_empty()
