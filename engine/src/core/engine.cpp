#include <blaine/core/engine.hpp>
#include <blaine/version.hpp>

#include <string>

namespace blaine::core
{

std::string startup_banner()
{
    return std::string{"blAIne Audio & Visual Studio "} +
           blaine::version_string;
}

}
