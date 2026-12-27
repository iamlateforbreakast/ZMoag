//
// Assets.h
// Locates the assets directory and builds the path of the files it contains
//
//

#ifndef _ASSETS_H_
#define _ASSETS_H_

#include <string>

namespace Assets
{
   // Select the assets directory. The first one set is used:
   //   1. the ZMOAG_ASSETS environment variable
   //   2. configuredDir (the assets_directory option)
   //   3. the "assets" directory next to the executable
   // Return false if the selected directory does not exist.
   bool init(const std::string& configuredDir);

   // The selected assets directory
   const std::string& directory();

   // Path of a file given relative to the assets directory, e.g. "gfx/splash.png"
   std::string path(const std::string& relativePath);
}

#endif
