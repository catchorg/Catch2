#!/usr/bin/env python3

#              Copyright Catch2 Authors
# Distributed under the Boost Software License, Version 1.0.
#   (See accompanying file LICENSE.txt or copy at
#        https://www.boost.org/LICENSE_1_0.txt)

# SPDX-License-Identifier: BSL-1.0

import json
import subprocess
import sys


def run_benchmark(self_test, name):
    result = subprocess.run(
        [
            self_test,
            name,
            "--reporter",
            "json",
            "--benchmark-no-analysis",
            "--benchmark-samples",
            "2",
        ],
        capture_output=True,
        text=True,
        timeout=30,
    )
    output = json.loads(result.stdout)
    runs = output["test-run"]["test-cases"][0]["runs"]
    return result.returncode, runs


def benchmarks_in(path):
    for event in path:
        if event["kind"] == "benchmark":
            yield event
        yield from benchmarks_in(event.get("path", []))


success_status, success_runs = run_benchmark(sys.argv[1], "Benchmark Fibonacci")
assert success_status == 0
successes = [
    benchmark
    for run in success_runs
    for benchmark in benchmarks_in(run["path"])
]
assert {benchmark["name"] for benchmark in successes} == {
    "Fibonacci 20",
    "Fibonacci 25",
    "Fibonacci 30",
    "Fibonacci 35",
}
for benchmark in successes:
    assert benchmark["details"]["samples"] == 2
    assert benchmark["details"]["iterations"] > 0
    assert benchmark["mean"]["value"] > 0
    assert "standard-deviation" in benchmark
    assert "outliers" in benchmark
    assert benchmark["path"] == []

failure_status, failure_runs = run_benchmark(sys.argv[1], "Failing benchmarks")
assert failure_status != 0
failures = [
    benchmark
    for run in failure_runs
    for benchmark in benchmarks_in(run["path"])
]
assert {benchmark["name"] for benchmark in failures} == {
    "Throwing benchmark",
    "Asserting benchmark",
    "FAIL'd benchmark",
}
assert all("error" in benchmark for benchmark in failures)
assert any(
    event["kind"] == "assertion"
    for benchmark in failures
    for event in benchmark["path"]
)
