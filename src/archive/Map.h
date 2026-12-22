#ifndef _MAP_H_
#define _MAP_H_

#include <fstream>
#include <vector>
#include <deque>
#include <list>
#include <string>
#include <stdio.h>
#include <MmiPixmap.h>
#include <algorithm>

#include "GfxStore.h"
#include "MapItem.h"
#include "MapListOfItem.h"
#include "MapData.h"

class Map
{
   public:
      Map();
      ~Map();
      int load(const char* filename);
      void loadMap(FILE *mapFile);
      void loadUnits(FILE *mapFile);
      void save(const char* filename);
      void newMap(Map* newMap);
      void resizeViewport(int newViewportWidth, int newViewportHeight);
      void moveViewport(int x, int y);
      list<MapItem*> getMapItem(int x, int y);
      void insertMapItem(int x, int y, MapItem *mapItem);
      void selectMapItem(int x, int y);
      int getHeight();
      int getWidth();
      int getViewportPosXPixel();
      int getViewportPosYPixel();
      int getViewportPosX();
      int getViewportPosY();
      MmiPixmap* getPixmap();
      void updateMapItem();
      void scroll(int dx, int dy);
      void selectFromViewport(int xviewport, int yviewport);
      list<int>* getUnitList();
   private:
	  MapData *map;
      MapListOfItem *mapItemArray;
      list<int> movingUnits;
      list<int> selectedMapItem;
      list<int> outOfBound;
	  GfxStore *gfx;
      MmiPixmap *selected;
      int height; 
      int width;    
      int viewportWidthPixel;
      int viewportHeightPixel;
      int viewportPosXPixel;
      int viewportPosYPixel;
      int viewportPosXMap;
      int viewportPosYMap;
      int bufferPosMapX;
      int bufferPosMapY;
      int bufferWidthPixel;
      int bufferHeightPixel;
      int bufferWidthTile;
      int bufferHeightTile;
      MmiPixmap *buffer;
      void buildBuffer(int x, int y);
      void moveUnits();
      int round(float f);
      typedef struct t_savefile_info
      {
         string gfx_library;
         string sfx_library;
         string ai_script_library;
         string plugin_library;
      } SavefileInfo;
      
      SavefileInfo saveFileInfo;
};

#endif
