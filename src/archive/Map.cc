#include "Map.h"
#include "MapMovingItem.h"
#include "../logger/Logger.h"
#include <ctype.h>
#include <fstream>

#define TILEWIDTH    64
#define TILEHEIGHT   64
#define SCROLLSPEED  16

extern Logger *log;
extern string home_directory;

Map::Map()
{
   log->info("Create Map\n");
   map = new MapData();
   mapItemArray = new MapListOfItem(map);
}

Map::~Map()
{
   log->info("Delete Map\n");
   delete map;
   delete mapItemArray;
}

int Map::load(const char* filename)
{
   ifstream mapFile(filename);
   string gfx_library_path, sfx_library_path, ai_script_library_path;
	
   if (mapFile)
   {
	   log->debug(5,"Reading file %s\n",filename);
	   
	   // Read the graphic lib name
	   mapFile >> saveFileInfo.gfx_library;
	   gfx_library_path = home_directory + string("/gfx/");
	   log->info("Using GFX libray %s %s\n", gfx_library_path.c_str(),saveFileInfo.gfx_library.c_str());
		
	   // Read the audio lib name
	   mapFile >> saveFileInfo.sfx_library;
	   sfx_library_path = home_directory + string("/sfx/");
	   log->info("Using SFX library %s %s\n", sfx_library_path.c_str(),saveFileInfo.sfx_library.c_str());
		
	   // Read the Ai lib name
	   mapFile >> saveFileInfo.ai_script_library;
	   ai_script_library_path = home_directory + string("/ai/");
	   log->info("Using AI Script library %s %s\n", ai_script_library_path.c_str(),saveFileInfo.ai_script_library.c_str());
		
	   // Read the List of Items
	   log->info("Loading Map Item List\n");
	   mapFile >> *mapItemArray;
	   fflush(stdout);
	   
	   // Read the list of units
	   log->info("Creating Unit List\n");	   
	   mapItemArray->returnMoveableItems(movingUnits);
	   
	   // Read the map
	   log->info("Loading Map\n");	   
	   mapFile >> *map;
	   width = map->getWidth();
	   height = map->getHeight();
	   if ((width<=0) || (height<=0))
	   {
		   log->error("Map Size is 0\n");
		   return -1;
	   }
	   log->info("Loaded successfully %s\n", filename);
	   gfx = new GfxStore(gfx_library_path.c_str(),saveFileInfo.gfx_library.c_str());
	   if (gfx->getSize() == 0) 
	   {
		   log->error("Gfx Store Size is 0\n");
		   return -1;
	   }
	   // The out of bound pixmap is always the last in the store
	   outOfBound.push_back(gfx->getSize());
	   // The selected pixmap is always n-1 in the store
	   selected = gfx->getPixmap(gfx->getSize()-2,0,0);
	   return 0;
   }
   else
   {
	   log->info("Failed to open %s\n", filename);
	   return -1;
   }
}

void Map::save(const char* filename)
{
   ofstream saveFile(filename);
     
   if (saveFile)
   {
        log->debug(5,"Saving file %s\n",filename);
		saveFile << saveFileInfo.gfx_library.c_str();
		saveFile << endl << endl;
		saveFile << saveFileInfo.sfx_library;
		saveFile << endl << endl;
		saveFile << saveFileInfo.ai_script_library;
		saveFile << endl << endl;
		saveFile << *mapItemArray;
		saveFile << endl;
		saveFile << *map;
   }
}

void Map::selectMapItem(int x, int y)
{
   static list<int>::const_iterator p;
   static list<int> temp;
   static bool unit_selected;
   static MapItem *pItem;
	
   unit_selected = false;
   if ((x>=0) && (y>=0) && (y<height) && (x<width))
   {
      temp = map->getMapItem(x,y);
      p=temp.begin();
      p++; // ignore the ground item in the list
      while (p!=temp.end())
      {
		 pItem = mapItemArray->getItem(*p);
         if (pItem->isControlable())
         {
         if ((pItem)->toggleSelect())
         {
            selectedMapItem.push_front(*p);
            unit_selected=true;
            log->info("Selected Unit at %d,%d\n",x,y);
         } 
         else
         {
            selectedMapItem.remove(*p);
            log->info("Unselected Unit at %d,%d\n",x,y);
         }
         }
         p++;
      }
      if (!unit_selected)
      {
         for (p=selectedMapItem.begin();p!=selectedMapItem.end();p++)
         {
			pItem = mapItemArray->getItem(*p);
			if (pItem->isMoveable())
               ((MapMovingItem*)pItem)->setDestination(x,y); 
         }
      }
   }
}

void Map::updateMapItem()
{
}

void Map::scroll( int dx, int dy)
{
   if (dx<0)
   {
      viewportPosXPixel = viewportPosXPixel - SCROLLSPEED;
      if (viewportPosXPixel<32)
      {
         if (bufferPosMapX>-height)
         {
            bufferPosMapX --;
            bufferPosMapY ++;
            //buildBuffer(bufferPosMapX, bufferPosMapY);
            viewportPosXPixel = viewportPosXPixel + 64;
         }
         else
            viewportPosXPixel = viewportPosXPixel + SCROLLSPEED;
      }
   }
   if (dx>0)
   {
      viewportPosXPixel = viewportPosXPixel + SCROLLSPEED;
      if (viewportPosXPixel+viewportWidthPixel > bufferWidthPixel)
      {
          if (bufferPosMapX+bufferWidthTile<width)
          {
             bufferPosMapX ++;
             bufferPosMapY --;
             //buildBuffer(bufferPosMapX, bufferPosMapY);
             viewportPosXPixel = bufferWidthPixel - viewportWidthPixel -64;
          }
          else
             viewportPosXPixel = viewportPosXPixel - SCROLLSPEED;
      }
   }
   if (dy<0)
   {
      viewportPosYPixel = viewportPosYPixel - SCROLLSPEED;
      if (viewportPosYPixel<16)
      {
         if (bufferPosMapY>-1)
         {
             bufferPosMapY--;
            bufferPosMapX--;
            //buildBuffer(bufferPosMapX, bufferPosMapY);
            viewportPosYPixel = viewportPosYPixel + 32;
         }
         else
            viewportPosYPixel = viewportPosYPixel + SCROLLSPEED;
      }
   }
   if (dy>0)
   {
      viewportPosYPixel = viewportPosYPixel + SCROLLSPEED;
      if (viewportPosYPixel+viewportHeightPixel> bufferHeightPixel)
      {
         if (bufferPosMapY+bufferHeightTile<height)
         {
            bufferPosMapY++;
            bufferPosMapX++;
            //buildBuffer(bufferPosMapX, bufferPosMapY);
            viewportPosYPixel = bufferHeightPixel - viewportHeightPixel - 32;
         }
         else
            viewportPosYPixel = viewportPosYPixel - SCROLLSPEED;
      }
   }
   buildBuffer(bufferPosMapX, bufferPosMapY);
}

void Map::buildBuffer(int x, int y)
{
   static list<int> c;
   static list<int>::const_iterator p;
   MapItem *pItem;
   static int i1,j1;
   static int map_coord_x, map_coord_y;
   static int indexItem;
   static MmiPixmap *pixmap;
   static float fi,fj,fi1,fj1;
   	
   moveUnits();
   //printf("Map::buildBuffer at %d %d\n", x, y);
   for (int j=0; j<bufferHeightTile*2; j++)
   {
      for (int i=0; i<bufferWidthTile; i++)
      {
		 map_coord_x = x+i+j/2+(j%2);
		 map_coord_y = y-i+j/2;
		 if ((map_coord_x<0) || (map_coord_y<0) || (map_coord_y>=height) || (map_coord_x>=width))
         {
			 c = outOfBound;
			 pixmap = gfx->getPixmap(gfx->getSize()-1,0,0);
             i1=i-(pixmap->getWidth()/64)+1;
             j1=j;
             buffer->bitBlit(i1*64+(j1%2)*32,j1*16-(pixmap->getHeight()*48/64)+16 -
	                         0, pixmap,0,0,pixmap->getWidth(),pixmap->getHeight());
		 }
         else
		 {
            c=map->getMapItem(map_coord_x,map_coord_y);
            if (map->isDiscovered(map_coord_x,map_coord_y))
		    {
               for (p=c.begin();p!=c.end();p++) 
               {
			      indexItem = *p;
		          pItem = mapItemArray->getItem(indexItem);         
			      if (pItem!=NULL)
			      {
			         pItem->advanceFrame(gfx->getNbFrames(pItem->getID(),pItem->getState()));
			         pixmap = gfx->getPixmap(pItem->getID(),pItem->getState(),pItem->getFrame());
			         if (pItem->getType()!=1)
			         {
			            i1=i-(pixmap->getWidth()/64)+1;
                        j1=j;
                        buffer->bitBlit(i1*64+(j1%2)*32,j1*16-(pixmap->getHeight()*48/64)+16 -
	                                 pItem->getLevel()*8, pixmap,0,0,pixmap->getWidth(),pixmap->getHeight());
                     }
                     else
                     {
                        pItem->getPos(fi,fj);
                        fi1=fi-(pixmap->getWidth()/64)+1;
                        fj1=fj;
                        //buffer->bitBlit(fi1*64,fj1*16-(pixmap->getHeight()*48/64)+16 -
                        //            pItem->getLevel()*8, pixmap,0,0,pixmap->getWidth(),pixmap->getHeight());
	                    buffer->bitBlit((fi-bufferPosMapX)*32-(fj-bufferPosMapY)*32,(fi-bufferPosMapY)*16+(fj-bufferPosMapX)*16-32, pixmap,0,0,pixmap->getWidth(),pixmap->getHeight());
                     }
                  }
	           }
            }
            else
            {
               pixmap = gfx->getPixmap(gfx->getSize()-3,0,0);
               i1=i-(pixmap->getWidth()/64)+1;
               j1=j;
               buffer->bitBlit(i1*64+(j1%2)*32,j1*16-(pixmap->getHeight()*48/64)+16 -
	                                 0, pixmap,0,0,pixmap->getWidth(),pixmap->getHeight());
            }
         }
      }
   }
   for (p=selectedMapItem.begin();p!=selectedMapItem.end();p++)
   {
      static float xs,ys;
	  pItem = mapItemArray->getItem(*p);
      pItem->getPos(xs,ys);
	  
      buffer->bitBlit((xs-bufferPosMapX)*32-(ys-bufferPosMapY)*32,(ys-bufferPosMapY)*16+(xs-bufferPosMapX)*16-32, selected,0,0,selected->getWidth(),selected->getHeight());
   }
}

int Map::getViewportPosXPixel()
{
   return viewportPosXPixel;
}

int Map::getViewportPosYPixel()
{
   return viewportPosYPixel;
}

MmiPixmap* Map::getPixmap()
{
   return buffer;
}

void Map::resizeViewport(int newViewportWidth, int newViewportHeight)
{
   this->viewportWidthPixel = newViewportWidth;
   this->viewportHeightPixel = newViewportHeight;
   bufferPosMapX = 1;
   bufferPosMapY = 1;
   bufferWidthPixel = viewportWidthPixel + 2*64+64;
   bufferWidthTile = bufferWidthPixel / 64;
   bufferHeightPixel = viewportHeightPixel + 96;
   bufferHeightTile = bufferHeightPixel / ( 64/2);
   viewportPosXPixel = 64+64/2;
   viewportPosYPixel = 32+32/2;
   buffer = new MmiPixmap( bufferWidthPixel, bufferHeightPixel);
   buildBuffer(bufferPosMapX,bufferPosMapY);
   log->info("Map::resizeViewport:\n"); 
   log->info("Buffer tile width =%d\n", bufferWidthTile);
   log->info("Buffer tile height =%d\n", bufferHeightTile);
   log->info("Buffer Pos X Map =%d\n", bufferPosMapX);
   log->info("Buffer Pos Y Map =%d\n", bufferPosMapY);
   log->info("Viewport Pos X Pixel =%d\n", viewportPosXPixel);
   log->info("Viewport Pos Y Pixel =%d\n", viewportPosYPixel);
}

void Map::moveViewport(int x, int y)
{
   viewportPosXPixel = 64+64/2;
   viewportPosYPixel = 32+32/2;
   bufferPosMapX = x;
   bufferPosMapY = y;
   buildBuffer(bufferPosMapX,bufferPosMapY);
   log->info("Map::moveViewport:\n"); 
   log->info("Buffer tile width =%d\n", bufferWidthTile);
   log->info("Buffer tile height =%d\n", bufferHeightTile);
   log->info("Viewport Pos X Pixel =%d\n", viewportPosXPixel);
   log->info("Viewport Pos Y Pixel =%d\n", viewportPosYPixel);
}

int Map::getViewportPosX()
{
   return bufferPosMapX + viewportPosXPixel/64;
}

int Map::getViewportPosY()
{
   return bufferPosMapY + viewportPosYPixel/32;
}

void Map::selectFromViewport(int xviewport, int yviewport)
{
   static int x;
   static int y;
   static int x1;
   static int y1;
   x = xviewport + viewportPosXPixel;
   y = yviewport + viewportPosYPixel;
   //printf("Click %d %d\n", x, y);
   y1 = (-x/2+y+16)/32+bufferPosMapY;
   x1 = ((x+y*2)-32)/64+bufferPosMapX;
   log->info("Click viewport %d %d %d %d\n",xviewport,yviewport,viewportPosXPixel,viewportPosYPixel);
   log->info("interim %d,%d\n",((x+y*2)-32),(-x/2+y+16));
   log->info("Click %d %d %d %d %d %d\n", x, y, x1, y1, bufferPosMapX, bufferPosMapY);
   selectMapItem(x1,y1);
}

void Map::moveUnits()
{
   static float x;
   static float x1;
   static int int_x;
   static int int_x1;
   static float y;
   static float y1;
   static int int_y;
   static int int_y1;
   static list<int>::const_iterator p;
   MapItem* pItem;

   if (movingUnits.size()>0)
   {
      p = movingUnits.begin();

      while (p != movingUnits.end())
      {
	     pItem = mapItemArray->getItem(*p);
         pItem->getPos(x,y);
         int_x = round(x);
         int_y = round(y);
         //log->info("SetDiscovered: %d,%d x= %f, y=%f\n",int_x,int_y,x,y);
         if (pItem->isControlable()) map->setDiscovered(true,int_x,int_y,2);
         pItem->update();
         pItem->getPos(x1,y1);
         int_x1 = round(x1);
         int_y1 = round(y1);
	     if ((int_x!=int_x1) || (int_y!=int_y1))
	     {
            if ((int_x1>=0) && (int_x1<width) && (int_y1>=0) && (int_y1<height))
            {
               map->removeMapItem(int_x,int_y,pItem->getID());
               map->insertMapItem(int_x1,int_y1,pItem->getID());
               //printf("Move to %d %d\n", x1, y1);
            }
	     }
		 p++;
      }
   }
}

list<int>* Map::getUnitList()
{
   return &movingUnits;
}

int Map::round(float f)
{
   if (f == int(f)) return int(f);
   else return int(f+1);
}
