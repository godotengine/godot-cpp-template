// Signal/SEH handlers would fight Godot's own crash handler, and there is no main() to own them.
#define DOCTEST_CONFIG_IMPLEMENT
#define DOCTEST_CONFIG_NO_POSIX_SIGNALS
#define DOCTEST_CONFIG_NO_WINDOWS_SEH
#include <doctest/doctest.h>

#include "native_test_runner.h"

#include <string>
#include <vector>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>

namespace {

// Plain C++ struct. Godot Variants held in statics would be destroyed after engine teardown.
struct CaseResult {
	std::string name;
	bool passed = true;
	std::vector<std::string> failures;
};

std::vector<CaseResult> g_results;
CaseResult g_current;
std::vector<std::string> g_subcase_stack;

struct CollectingReporter : public doctest::IReporter {
	explicit CollectingReporter(const doctest::ContextOptions &) {}

	void report_query(const doctest::QueryData &) override {}
	void test_run_start() override {}
	void test_run_end(const doctest::TestRunStats &) override {}

	void test_case_start(const doctest::TestCaseData &in) override {
		g_current = CaseResult();
		g_current.name = in.m_name;
		g_subcase_stack.clear();
	}

	void test_case_reenter(const doctest::TestCaseData &) override {
		g_subcase_stack.clear();
	}

	void test_case_end(const doctest::CurrentTestCaseStats &) override {
		g_current.passed = g_current.failures.empty();
		g_results.push_back(g_current);
	}

	void test_case_exception(const doctest::TestCaseException &e) override {
		g_current.failures.push_back(subcasePrefix() + "exception: " + e.error_string.c_str());
	}

	void subcase_start(const doctest::SubcaseSignature &in) override {
		g_subcase_stack.push_back(in.m_name.c_str());
	}

	void subcase_end() override {
		if (!g_subcase_stack.empty()) {
			g_subcase_stack.pop_back();
		}
	}

	void log_assert(const doctest::AssertData &ad) override {
		if (!ad.m_failed) {
			return;
		}
		std::string msg = subcasePrefix() + std::string(ad.m_file) + ":" + std::to_string(ad.m_line) + ": " + ad.m_expr;
		if (ad.m_decomp.size() > 0) {
			msg += " (" + std::string(ad.m_decomp.c_str()) + ")";
		}
		g_current.failures.push_back(msg);
	}

	// Prefixes a failure with the active SUBCASE path (if any), e.g. "[team count 17] " - without
	// this, a loop-of-SUBCASEs test (like SeasonScheduler's team-count sweep) only ever reports its
	// outer TEST_CASE name, not which specific input broke.
	static std::string subcasePrefix() {
		if (g_subcase_stack.empty()) {
			return "";
		}
		std::string prefix = "[";
		for (size_t i = 0; i < g_subcase_stack.size(); i++) {
			if (i > 0) {
				prefix += " > ";
			}
			prefix += g_subcase_stack[i];
		}
		prefix += "] ";
		return prefix;
	}

	void log_message(const doctest::MessageData &) override {}
	void test_case_skipped(const doctest::TestCaseData &) override {}
};

} // namespace

REGISTER_REPORTER("rr_collect", 1, CollectingReporter);

void NativeTestRunner::_bind_methods() {
	ClassDB::bind_method(D_METHOD("run_all"), &NativeTestRunner::runAll);
}

Dictionary NativeTestRunner::runAll() {
	g_results.clear();

	doctest::Context context;
	context.setOption("reporters", "rr_collect");
	context.setOption("no-colors", true);
	context.run();

	int passed = 0;
	int failed = 0;
	Array cases;
	for (const CaseResult &r : g_results) {
		Dictionary entry;
		entry["name"] = String::utf8(r.name.c_str());
		entry["passed"] = r.passed;
		PackedStringArray failures;
		for (const std::string &f : r.failures) {
			failures.append(String::utf8(f.c_str()));
		}
		entry["failures"] = failures;
		cases.append(entry);
		r.passed ? ++passed : ++failed;
	}
	g_results.clear();

	Dictionary out;
	out["passed"] = passed;
	out["failed"] = failed;
	out["cases"] = cases;
	return out;
}
