/* Output from p2c, the Pascal-to-C translator */
/* From input file "normalf.pas" */


/*
[ INHERIT('DEKL.PEN','ORDERINGS.PEN','SERVICE.PEN'),ENVIRONMENT ('NORMALF.PEN')]
*/



#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "orderings.inc"
#include "service.inc"
#include "zkette.inc"


boolean no_ip_handling;   /* von inout.pas */






simple_list *schnitt(l1, l2, ord_type, function_g_, syllabl_table_)
   simple_list *l1;
   simple_list *l2;
   int ord_type;
   g_type function_g_;
   table syllabl_table_;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level :                     called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :                                                      **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   table syllabl_table;
   simple_list *ptr1;
   simple_list *ptr2;
   int alpha1, alpha2;
   int omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      function_g[alpha1] = function_g_[alpha1];

   omega = sizeof( *syllabl_table_ ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         syllabl_table[alpha1][alpha2] = syllabl_table_[alpha1][alpha2];

   ptr1 = NULL;
   if (l2 != NULL)
   {
      do
      {
         if (drin(l2->word, l1, ord_type, function_g, syllabl_table))
         {
            ptr2 = (simple_list *)malloc(sizeof(simple_list));
            ptr2->word = l2->word;
            ptr2->next_x = ptr1;
            ptr1 = ptr2;
         }
         l2 = l2->next_x;
      } while (l2 != NULL);
   }
   return (ptr1);
}







int anzahl(l1)
   simple_list *l1;
{
   integer count;

   count = 0;
   while (l1 != NULL)
   {
      count++;
      l1 = l1->next_x;
   }
   return (count);

}










sons(sons_list, father, rule)
   list **sons_list;
   wort father;
   regelmenge *rule;
{


   /***********************************************************************/
   /**                                                                   **/
   /** level :                     called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :                                                      **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   list *new_son;
   wort front1;
   wort front2;
   wort element;
   integer position;


   *sons_list = NULL;
   while (rule != NULL)
   {
      element = father;
      memcpy(front1.str,
        "                                                                                                                                                                                                                                                               ",
        sizeof(zkette));
      front1.length = 0;
      position = index1(element, rule->r.links);
      while (position > 0)
      {
         new_son = (list *)malloc(sizeof(list));

         front2 = substr1(element, 1, position - 1);
         new_son->word = conc1(conc1(conc1(front1, front2),
                                     rule->r.rechts), substr1(element,
               position + rule->r.links.length,
               element.length - rule->r.links.length - position + 1));

         new_son->open_next = *sons_list;
         new_son->weight = 1;
         *sons_list = new_son;

         front1 = conc5(conc1(front1, front2),
                        element.str[position - 1]);
         element = substr1(element, position + 1,
                           element.length - position);
         position = index1(element, rule->r.links);
      }

      rule = rule->next_x;
   }
}















insert_close(sons_list, inserted, ord_type, function_g_,
             syllabl_table, open, close, set_of_rules)
   list *sons_list;
   boolean *inserted;
   int ord_type;
   g_type function_g_;
   table syllabl_table;
   list *open;
   list *close;
   regelmenge *set_of_rules;
{


   /***********************************************************************/
   /**                                                                   **/
   /** level :                     called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :                                                      **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   list *search_ptr;
   list *close_ptr;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];
   no_ip_handling = true;

   *inserted = false;
   if (open->close_next == NULL)
   {
      *inserted = true;
      open->close_next = sons_list;
      sons_list->close_next = NULL;
   }
   else
   {
      close_ptr = open;
      search_ptr = open->close_next;

      while ((smaller(ord_type, sons_list->word, search_ptr->word,
                      function_g, syllabl_table, set_of_rules) == 1
              || smaller(ord_type, sons_list->word, search_ptr->word,
                         function_g, syllabl_table,
                         set_of_rules) == -1)
             && search_ptr->close_next != NULL)
      {
         close_ptr = close_ptr->close_next;
         search_ptr = search_ptr->close_next;
      }

      if (smaller(ord_type, sons_list->word, search_ptr->word,
                  function_g, syllabl_table, set_of_rules) != 1
          && smaller(ord_type, sons_list->word, search_ptr->word,
                     function_g, syllabl_table, set_of_rules) != -1)
      {
         if (smaller(ord_type, search_ptr->word, sons_list->word,
                     function_g, syllabl_table, set_of_rules) != 0)
         {
            *inserted = true;
            close_ptr->close_next = sons_list;
            sons_list->close_next = search_ptr;
         }
      }
      else
      {
         *inserted = true;
         search_ptr->close_next = sons_list;
         sons_list->close_next = NULL;
      }
   }
   no_ip_handling = false;

}






insert_open(sons_list, open, close)
   list **sons_list;
   list **open;
   list **close;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level :                     called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :                                                      **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   list *search_ptr;
   list *open_ptr;

   if ((*open)->open_next == NULL)
   {
      (*open)->open_next = *sons_list;
      *sons_list = (*sons_list)->open_next;
      (*open)->open_next->open_next = NULL;
   }
   else
   {
      open_ptr = *open;
      search_ptr = (*open)->open_next;

      while (search_ptr->weight <= (*sons_list)->weight
             && search_ptr->open_next != NULL)
      {
         search_ptr = search_ptr->open_next;
         open_ptr = open_ptr->open_next;
      }

      if (search_ptr->weight > (*sons_list)->weight)
      {
         open_ptr->open_next = *sons_list;
         *sons_list = (*sons_list)->open_next;
         open_ptr->open_next->open_next = search_ptr;
      }
      else
      {
         search_ptr->open_next = *sons_list;
         *sons_list = (*sons_list)->open_next;
         search_ptr->open_next->open_next = NULL;
      }
   }
}















normalform(crit_pair, set_of_rules, ord_type, function_g_,
           syllabl_table, norm_list)
   wort crit_pair;
   regelmenge *set_of_rules;
   int ord_type;
   g_type function_g_;
   table syllabl_table;
   simple_list **norm_list;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level :                     called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :                                                      **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   boolean inserted;
   boolean found;
   simple_list *new_norm;
   list *sons_list;
   list *open;
   list *close;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];
   *norm_list = NULL;
   close = (list *)malloc(sizeof(list));
   open = close;
   close->word = crit_pair;
   close->close_next = NULL;
   close->open_next = NULL;
   found = false;

   do
   {
      sons(&sons_list, open->word, set_of_rules);
      if (sons_list == NULL)
      {
         found = true;
         new_norm = (simple_list *)malloc(sizeof(simple_list));
         new_norm->word = open->word;
         new_norm->next_x = *norm_list;
         *norm_list = new_norm;
      }
      else
      {
         while (sons_list != NULL)
         {

            insert_close(sons_list, &inserted, ord_type, function_g,
                         syllabl_table, open, close, set_of_rules);
            if (inserted)
               insert_open(&sons_list, &open, &close);
            else
               sons_list = sons_list->open_next;
         }

      }
      open = open->open_next;
   } while (open != NULL);

   /*while close<>nil do
begin
sons_list:=close^.close_next;
dispose(close);
close:=sons_list;
end*/

}




/* End. */
