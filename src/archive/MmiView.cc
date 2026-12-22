#include "MmiView.h"
#include <gdk/gdk.h>
#include "MmiPixmap.h"
#include <stdio.h>
#include <stdlib.h>
#include "../logger/Logger.h"

extern Logger *log;

MmiView::MmiView()
{
   widget = gtk_drawing_area_new();
   gtk_drawing_area_size(GTK_DRAWING_AREA(widget), 640, 480);
   int xmouse;
   int ymouse;
   gtk_signal_connect (GTK_OBJECT (widget), "motion_notify_event",
                        (GtkSignalFunc) &MmiView::motion_notify_event, (gpointer)this);
   gtk_signal_connect (GTK_OBJECT (widget), "leave_notify_event",
                        (GtkSignalFunc) &MmiView::leave_notify_event, (gpointer)this);
   gtk_signal_connect (GTK_OBJECT (widget), "enter_notify_event",
                        (GtkSignalFunc) &MmiView::enter_notify_event, (gpointer)this);
   gtk_widget_set_events (widget, GDK_EXPOSURE_MASK
                          | GDK_LEAVE_NOTIFY_MASK
                          | GDK_ENTER_NOTIFY_MASK
                          | GDK_BUTTON_PRESS_MASK
                          | GDK_POINTER_MOTION_MASK
                          | GDK_POINTER_MOTION_HINT_MASK);
   gtk_widget_show(widget);
   cursor_in_window = true;
}

MmiView::~MmiView()
{
}

GtkWidget* MmiView::get_widget()
{
   return widget;
}

int MmiView::width()
{
   return widget->allocation.width;
}

int MmiView::height()
{
   return widget->allocation.height;
}

void MmiView::update(Map* map)
{
   int dx=0;
   int dy=0;
   
   if (cursor_in_window)
   {
      if ((xmouse>=0) && (xmouse<=scrollBorderWidth))
      {
         dx=-1;
      }
      if ((xmouse<width()) && (xmouse>=width()-scrollBorderWidth))
      {
         dx=1;
      }
      if ((ymouse>=0) && (ymouse<=scrollBorderWidth))
      {
         dy=-1;
      }
      if ((ymouse<height()) && (ymouse>=height()-scrollBorderWidth))
      {
         dy=1;
      }
      map->scroll(dx,dy);
   }
   MmiPixmap *p=map->getPixmap();
   (map->getPixmap())->copyToWidget(widget,map->getViewportPosXPixel(),map->getViewportPosYPixel());
}

gint MmiView::leave_notify_event(GtkWidget *widget,GdkEventMotion *event, gpointer data)
{
   ((MmiView*)data)->cursor_in_window = false;
}

gint MmiView::enter_notify_event(GtkWidget *widget,GdkEventMotion *event, gpointer data)
{
   ((MmiView*)data)->cursor_in_window = true;
}

gint MmiView::motion_notify_event(GtkWidget *widget,GdkEventMotion *event, gpointer data)
{
   int x,y;
   GdkModifierType state;
   
   if (event->is_hint)
       gdk_window_get_pointer (event->window, &x, &y, &state);
   else
   {
      x = (int)(event->x);
      y = (int)(event->y);
   }
   ((MmiView*)data)->xmouse = x;
   ((MmiView*)data)->ymouse = y;  
}
