# Contributing to RouteLab

Keep each change small enough to explain in a code review. For larger features, start by checking the [roadmap](docs/roadmap.md) and discussing the intended behavior.

## Local checks

1. Follow the [build instructions](README.md#run-the-demo) and start with passing tests.
2. Add a test that captures the behavior you want to change. Include a boundary case when it matters.
3. Make the smallest change that passes the test. Keep rendering and terminal I/O out of the grid library.
4. Format the C++ files you touched using the repository's `.clang-format`. For example, run `clang-format -i src/grid.cpp tests/grid_tests.cpp`. With Xcode, use `xcrun clang-format` if the command is missing from your path.
5. Rebuild and run CTest again. Check the demo if the output changed.

## Pull requests

Explain what changed, the reason for the design, and how you verified it. Mention changes in memory use or running time where relevant. Update the documentation if observable behavior changes. GitHub Actions is configured to build and test on Linux, macOS, and Windows.

Example commit subjects include `test: cover writes beyond the right edge` and `docs: explain row-major indexing`.
