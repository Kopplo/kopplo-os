# Contribute

New packages are the best place to start: see [docs/packages.md](docs/packages.md).

- Run the tests first: `cmake -S tests -B build-tests && cmake --build build-tests && ./build-tests/kopplo_tests`
- Check packages and the page: `python3 tools/pack.py --check && python3 tools/page.py --check`
- Keep the core neutral: nothing about a brand, service or country in `components/kopplo_core`.
- Say in the pull request which device you tested with, and what you could not test.
- Never commit passwords, tokens, or addresses from your own home.

Contributions are under the Apache 2.0 license.
