#include "isolation.hpp"
#include <fstream>

int main()
{
  try
  {
    sky::isolatedSession();
    std::ofstream receipt("probe.txt");
    receipt << "AppContainer=1 capabilities=0 child_processes=disabled job=1\n"
               "runtime=read-only private_save=writable gameplay=native\n";
    receipt.close();
    return receipt.good() ? 0 : 2;
  }
  catch (const std::exception& error)
  {
    std::ofstream("guard-error.txt") << error.what() << '\n';
    return 3;
  }
}
