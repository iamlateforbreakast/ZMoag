#include <gtk/gtk.h>
#include <stdio.h>
#include "../map/Map.h"

class MmiView
{
   
   public:
      MmiView();
      ~MmiView();
      GtkWidget *get_widget();
      int xmouse;
      int ymouse;
      void update(Map *map);
      void select(int x,int y);
      int width();
      int height();
   private:
      GtkWidget* widget;
      bool cursor_in_window;   
      static const int scrollBorderWidth=64;
      static gint motion_notify_event( GtkWidget *widget,
                                GdkEventMotion *event, gpointer data );
      static gint leave_notify_event( GtkWidget *widget,
                                GdkEventMotion *event, gpointer data );
      static gint enter_notify_event( GtkWidget *widget,
                                GdkEventMotion *event, gpointer data );
};
