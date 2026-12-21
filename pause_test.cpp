// Tests all classes, used to measure the code coverage
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>

#include "pausemenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

} //~namespace

int main()
{
  {
    const char * const argv[] = { "Pause", "0.1" };
    const auto start = std::chrono::steady_clock::now();
    ribi::PauseMenuDialog::Execute(2, argv);
    const auto duration = std::chrono::steady_clock::now() - start;
    check(duration >= std::chrono::milliseconds(100), "Pause for the given time");
  }
  {
    // An invalid time results in the default pause
    const char * const argv[] = { "Pause", "not a number" };
    ribi::PauseMenuDialog::Execute(2, argv);
  }
  check(!ribi::PauseMenuDialog::GetAbout().CreateAboutText().empty(), "GetAbout");
  check(ribi::PauseMenuDialog::GetVersion() == "2.0", "GetVersion");
  check(!ribi::PauseMenuDialog::GetVersionHistory().empty(), "GetVersionHistory");

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
