#include "MmiView.h"
#include "MmiMenuBar.h"
#include "MmiToolBar.h"
#include "MmiStatusBar.h"
#include "../map/Map.h"
#include <gtk/gtk.h>

#define MMI_WIDTH  800
#define MMI_HEIGHT 600
#define MMI_TITLE  "Test"
#define MMI_UPDATE_PERIOD 50

class Mmi
{
   public:
      Mmi(int argc, char *argv[]);
      ~Mmi();
      void main();
      static void save(GtkWidget *widget,gpointer data);
      static void load(GtkWidget *widget,gpointer data);
      static void quit(gpointer data);
      static void select(GtkWidget *widget,GdkEventButton *event, gpointer data);
      void update();      
   private:
      MmiView      *view;
      MmiMenuBar   *menu_bar;   
      MmiToolBar   *side_panel;
      MmiStatusBar *status_bar;
      GtkWidget    *top_window;
      GtkWidget    *vbox;
      GtkWidget    *hbox;
      Map          *map;
      guint        timer;
};

gint updt(gpointer data);
