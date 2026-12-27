//
// Assets.cpp
//
//
//

#include <cstdlib>
#include <filesystem>
#include <system_error>

#include <SDL3/SDL.h>

#include <Assets.h>

static std::string assets_directory;

bool Assets::init(const std::string& configuredDir)
{
   const char* environment_dir = std::getenv("ZMOAG_ASSETS");

   if (environment_dir && *environment_dir)
   {
      assets_directory = environment_dir;
   }
   else if (!configuredDir.empty())
   {
      assets_directory = configuredDir;
   }
   else
   {
      // Owned by SDL, already ends with a path separator
      const char* base_path = SDL_GetBasePath();
      assets_directory = std::string(base_path ? base_path : "./") + "assets";
   }

   std::error_code ec;
   return std::filesystem::is_directory(assets_directory, ec);
}

const std::string& Assets::directory()
{
   return assets_directory;
}

std::string Assets::path(const std::string& relativePath)
{
   return assets_directory + "/" + relativePath;
}
