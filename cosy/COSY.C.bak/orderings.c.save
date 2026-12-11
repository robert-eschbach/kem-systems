/* Output from p2c, the Pascal-to-C translator */
/* From input file "orderings.pas" */


/*
[ENVIRONMENT('ORDERINGS.PEN'),INHERIT('DEKL.PEN')]
*/


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "zkette.inc"
#include "ip_handling.inc"





char incomp_pairs;   /*von inout.pas*/
char lex_ord_dir;   /*von inout.pas*/
boolean no_ip_handling;   /*von inout.pas*/
rl_status_typ rl_status;   /*von inout.pas*/
g_type function_g;   /*von knuthbend.pas*/
g_type ro;   /*von knuthbend.pas*/




int lexical_order(x, y, syllable_table)
   wort x;
   wort y;
   table syllable_table;
{  /**LEXICAL_ORDER**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                    called_by : ORDERING_TYPE_III        **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**                                                                   **/
   /**      -val. : x,y             |  zu vergleichende Worte            **/
   /**              syllable_table  |  repraesentiert die Vorordnung <.  **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /** LEXICAL_ORDER = true <==> x <. y                                  **/
   /**                                                                   **/
   /***********************************************************************/
   integer lex;
   integer ptr;


   lex = 0;
   ptr = 1;

   if (lex_ord_dir == 1)
   {   /*von links nach rechts*/
      while (lex == 0 && ptr <= x.length && ptr <= y.length)
      {
         if (x.str[ptr - 1] != y.str[ptr - 1])
            lex = 1;
         else
            ptr++;
      }
      if (ptr <= y.length)
      {
         if (ptr <= x.length)
            lex = syllable_table[y.str[ptr - 1] - F_CHAR]
              [x.str[ptr - 1] - F_CHAR];
         else
            lex = 1;
      }
   }
   else
   {  /*von rechts nach links*/
      while (lex == 0 && ptr <= x.length && ptr <= y.length)
      {
         if (x.str[x.length - ptr] != y.str[y.length - ptr])
            lex = 1;
         else
            ptr++;
      }
      if (ptr <= y.length)
      {
         if (ptr <= x.length)
            lex = syllable_table[y.str[y.length - ptr] - F_CHAR]
              [x.str[x.length - ptr] - F_CHAR];
         else
            lex = 1;
      }
   }

   return (lex);
}  /**LEXICAL_ORDER**/












int lexical_order_ascii(x, y)
   wort x;
   wort y;
{  /**LEXICAL_ORDER_ASCII**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                    called_by : ORDERING_TYPE_II         **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**                                                                   **/
   /**      -val. : x,y             |  zu vergleichende Worte            **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /** LEXICAL_ORDER_ASCII = true <==> x <. y     ( wobei:  a <. b )     **/
   /**                                                                   **/
   /***********************************************************************/
   integer lex;
   integer ptr;


   lex = 0;
   ptr = 1;

   if (lex_ord_dir == 1)
   {   /*von links nach rechts*/
      while (lex == 0 && ptr <= x.length && ptr <= y.length)
      {
         if (x.str[ptr - 1] != y.str[ptr - 1])
            lex = 1;
         else
            ptr++;
      }
      if (ptr <= y.length)
      {
         if (ptr <= x.length)
         {
            if (x.str[ptr - 1] < y.str[ptr - 1])
               lex = 1;
            else
               lex = 0;
         }
         else
            lex = 1;
      }
   }
   else
   {  /*von rechts nach links*/
      while (lex == 0 && ptr <= x.length && ptr <= y.length)
      {
         if (x.str[x.length - ptr] != y.str[y.length - ptr])
            lex = 1;
         else
            ptr++;
      }
      if (ptr <= y.length)
      {
         if (ptr <= x.length)
         {
            if (x.str[x.length - ptr] < y.str[y.length - ptr])
               lex = 1;
            else
               lex = 0;
         }
         else
            lex = 1;
      }
   }

   return (lex);
}  /**LEXICAL_ORDER_ASCII**/

















int ordering_type_i(x, y, syllable_table)
   wort x;
   wort y;
   table syllable_table;
{  /**ORDERING_TYPE_I**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                    called_by : SMALLER                  **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /**                                                                   **/
   /**      -val. : x,y             |  zu vergleichende Worte            **/
   /**              syllable_table  |  repraesentiert die Vorordnung <.  **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /** ORDERING_TYPE_I = true <==> |x| < |y| oder                        **/
   /**                            (|x| = |y| und x <. y)                 **/
   /**                                                                   **/
   /***********************************************************************/
   integer ord1;
   integer ptr;


   if (x.length > y.length)
      ord1 = 0;
   else if (x.length < y.length)
      ord1 = 1;
   else if (lex_ord_dir == 1)
   {
      ptr = 1;
      while (ptr <= x.length && x.str[ptr - 1] == y.str[ptr - 1])
         ptr++;
      if (ptr > x.length)
         ord1 = 0;
      else
         ord1 = syllable_table[y.str[ptr - 1] - F_CHAR]
           [x.str[ptr - 1] - F_CHAR];
   }
   else
   {
      ptr = 1;
      while (ptr <= x.length
             && x.str[x.length - ptr] == y.str[y.length - ptr])
         ptr++;
      if (ptr > x.length)
         ord1 = 0;
      else
         ord1 = syllable_table[y.str[y.length - ptr] - F_CHAR]
           [x.str[x.length - ptr] - F_CHAR];
   }

   return (ord1);
   /*writeln('arg1: ',x.str:x.length,' l: ',x.length,' arg2: ',y.str:y.length,' l: ',y.length,' erg: ',ord1);*/

   /*x.length=y.length*/

   /*von links nach rechts*/
   /*von rechts nach links*/
}  /**ORDERING_TYPE_I**/




int count_a(x, a)
   wort x;
   char a;
{

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                    called_by : ORDERING_TYPE_II         #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -val. : x,a                                                  #*/
   /*#                                                                   #*/
   /*# description :                                                     #*/
   /*# -----------                                                       #*/
   /*# COUNT_A = 'a'-Laenge von x                                        #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   integer ptr;
   integer cnt;
   int forlim;

   cnt = 0;
   forlim = x.length;
   for (ptr = 0; ptr < forlim; ptr++)
   {
      if (x.str[ptr] == a)
         cnt++;
   }
   return (cnt);
}






int ordering_type_ii(x, y)
   wort x;
   wort y;
{  /**ORDERING_TYPE_II**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                    called_by : SMALLER                  **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : x,y             | zu vergleichende Worte             **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /** ORDERING_TYPE_II = true <==>('a'-Laenge von x < 'a'-Laenge von y) **/
   /**                    oder (('a'-Laenge von x = 'a'-Laenge von y)    **/
   /**                          und x <. y  (wobei a <. b ))             **/
   /**                                                                   **/
   /***********************************************************************/
   integer x_a;
   integer y_a;
   integer ord2;




   x_a = count_a(x, 'a');
   y_a = count_a(y, 'a');
   if (x_a < y_a)
      ord2 = 1;
   else if (x_a == y_a)
      ord2 = lexical_order_ascii(x, y);
   else
      ord2 = 0;
   return (ord2);
}  /**ORDERING_TYPE_II**/






int ordering_type_iii(x, y, g_, syllable_table)
   wort x;
   wort y;
   g_type g_;
   table syllable_table;
{  /**ORDERING_TYPE_III**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                    called_by :  SMALLER                 **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : x,y             |  zu vergleichende Worte            **/
   /**              syllable_table  |  repraesentiert die Vorordnung <.  **/
   /**      -val. : x,y,g                                                **/
   /**                                                                   **/
   /**     -glob. : function LEXICAL_ORDER                               **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /** ORDERING_TYPE_III = true <==> (Summe g[ord(v)] < Summe g[ord(w)]) **/
   /**                          oder ((Summe g[ord(v)] = Summe g[ord(w)])**/
   /**                                und (x <. y))                      **/
   /**                       fuer alle v aus x, w aus y                  **/
   /**                                                                   **/
   /***********************************************************************/
   g_type g;
   integer g_x;
   integer g_y;
   integer ptr;
   integer ord3;
   int forlim;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      g[alpha] = g_[alpha];

   g_x = 0;
   forlim = x.length;
   for (ptr = 0; ptr < forlim; ptr++)
      g_x += g[x.str[ptr] - 1];
   g_y = 0;
   forlim = y.length;
   for (ptr = 0; ptr < forlim; ptr++)
      g_y += g[y.str[ptr] - 1];
   if (g_x < g_y)
      ord3 = 1;
   else if (g_x == g_y)
      ord3 = lexical_order(x, y, syllable_table);
   else
      ord3 = 0;
   return (ord3);
}  /**ORDERING_TYPE_III**/



int ordering_type_jo(x, y, g_, syllable_table)
   wort x;
   wort y;
   g_type g_;
   table syllable_table;
{
   g_type g;
   wort x1;
   wort w;
   wort y1;
   integer ptr;
   integer i;
   integer j;
   boolean zu_lang;
   int forlim;
   int forlim1;
   int forlim2;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      g[alpha] = g_[alpha];

   zu_lang = false;
   memcpy(x1.str,
     "                                                                                                                                                                                                                                                               ",
     sizeof(zkette));
   x1.length = 0;
   memcpy(w.str,
     "                                                                                                                                                                                                                                                               ",
     sizeof(zkette));
   w.length = 0;
   for (ptr = x.length - 1; ptr >= 0; ptr--)
   {
      *w.str = x.str[ptr];
      w.length = 1;
      forlim1 = x1.length;
      for (i = 0; i < forlim1; i++)
      {
         if (w.length + ro[x.str[ptr] - 1] > MAXLENG)
         {
            zu_lang = true;
            goto _L1;
         }
         forlim2 = ro[x.str[ptr] - 1];
         for (j = 1; j <= forlim2; j++)
         {
            w.length++;
            w.str[w.length - 1] = x1.str[i];
         }
      }
      x1 = w;
   }

   memcpy(y1.str,
     "                                                                                                                                                                                                                                                               ",
     sizeof(zkette));
   y1.length = 0;
   memcpy(w.str,
     "                                                                                                                                                                                                                                                               ",
     sizeof(zkette));
   w.length = 0;
   for (ptr = y.length - 1; ptr >= 0; ptr--)
   {
      *w.str = y.str[ptr];
      w.length = 1;
      forlim2 = y1.length;
      for (i = 0; i < forlim2; i++)
      {
         if (w.length + ro[x.str[ptr] - 1] > MAXLENG)
         {
            zu_lang = true;
            goto _L1;
         }
         forlim = ro[y.str[ptr] - 1];
         for (j = 1; j <= forlim; j++)
         {
            w.length++;
            w.str[w.length - 1] = y1.str[i];
         }
      }
      y1 = w;
   }

   /*   writeln(x1.str:x1.length,'< >',y1.str:y1.length);*/

_L1:
   if (zu_lang)
   {
      printf("\n  ---> ERROR: Wordlength > %5d\n\n", MAXLENG);
      return (ordering_type_iii(x, y, g, syllable_table));
   }
   else
      return (ordering_type_iii(x1, y1, g, syllable_table));

}  /**ORDERING_TYPE_J0**/






int ordering_type_jo1(x, y, g_, syllable_table)
   wort x;
   wort y;
   g_type g_;
   table syllable_table;
{
   int result;
   g_type g;
   integer g_x;
   integer g_y;
   integer m_x;
   integer m_y;
   integer hm_x;
   integer hm_y;
   integer lex;
   integer i;
   integer ptr_x;
   integer ptr_y;
   boolean ende_x;
   boolean ende_y;
   boolean unentschieden;
   int forlim;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      g[alpha] = g_[alpha];

   g_x = 0;
   g_y = 0;
   for (ptr_x = x.length - 1; ptr_x >= 0; ptr_x--)
      g_x = g_x * ro[x.str[ptr_x] - 1] + g[x.str[ptr_x] - 1];
   for (ptr_y = y.length - 1; ptr_y >= 0; ptr_y--)
      g_y = g_y * ro[y.str[ptr_y] - 1] + g[y.str[ptr_y] - 1];

   printf("%.*s g: %12d  - %.*s g: %12d\n",
          x.length, x.str, g_x, y.length, y.str, g_y);

   if (g_x < g_y)
      result = 1;
   else if (g_x > g_y)
      result = 0;
   else
   {
      if (lex_ord_dir == 1)
      {   /*von links nach rechts*/
         m_x = 1;
         m_y = 1;
         hm_x = 1;
         hm_y = 1;
         ptr_x = 1;
         ptr_y = 1;
         ende_x = false;
         ende_y = false;
         unentschieden = true;
         printf(" mx:%2d", m_x);
         printf(" my:%2d", m_y);
         while (unentschieden)
         {
            if (ptr_x > x.length)
               ende_x = true;
            if (ptr_y > y.length)
               ende_y = true;
            if (ende_x || ende_y)
               unentschieden = false;
            else if (x.str[ptr_x - 1] != y.str[ptr_y - 1])
               unentschieden = false;
            else if (hm_x > hm_y)
            {
               hm_x -= hm_y;
               ptr_y++;
               if (ptr_y <= y.length)
               {
                  m_y *= ro[y.str[ptr_y - 2] - 1];
                  hm_y = m_y;
                  printf(" my:%2d", m_y);
               }
            }
            else if (hm_x < hm_y)
            {
               hm_y -= hm_x;
               ptr_x++;
               if (ptr_x <= x.length)
               {
                  m_x *= ro[x.str[ptr_x - 2] - 1];
                  hm_x = m_x;
                  printf(" mx:%2d", m_x);
               }
            }
            else
            {
               ptr_x++;
               if (ptr_x <= x.length)
               {
                  m_x *= ro[x.str[ptr_x - 2] - 1];
                  hm_x = m_x;
                  printf(" mx:%2d", m_x);
               }
               ptr_y++;
               if (ptr_y <= y.length)
               {
                  m_y *= ro[y.str[ptr_y - 2] - 1];
                  hm_y = m_y;
                  printf(" my:%2d", m_y);
               }
            }
         }

         if (ende_y)
            lex = 0;   /*x>=y*/
         else if (ende_x)
            lex = 1;   /*x<y*/
         else
         {
            lex = syllable_table[y.str[ptr_y - 1] - F_CHAR]
              [x.str[ptr_x - 1] - F_CHAR];
            printf("  u:%c %c\n", y.str[ptr_y - 1], x.str[ptr_x - 1]);
         }

      }
      else
      {  /*von rechts nach links*/
         m_x = 1;
         forlim = x.length - 2;
         for (i = 0; i <= forlim; i++)
            m_x *= ro[x.str[i] - 1];
         hm_x = m_x;
         m_y = 1;
         forlim = y.length - 2;
         for (i = 0; i <= forlim; i++)
            m_y *= ro[y.str[i] - 1];
         hm_y = m_y;
         ptr_x = x.length;
         ptr_y = y.length;
         ende_x = false;
         ende_y = false;
         unentschieden = true;
         printf(" mx:%2d", m_x);
         printf(" my:%2d", m_y);

         while (unentschieden)
         {
            if (ptr_x < 1)
               ende_x = true;
            if (ptr_y < 1)
               ende_y = true;
            if (ende_x || ende_y)
               unentschieden = false;
            else if (x.str[ptr_x - 1] != y.str[ptr_y - 1])
               unentschieden = false;
            else if (hm_x > hm_y)
            {
               hm_x -= hm_y;
               ptr_y--;
               if (ptr_y >= 1)
               {
                  m_y /= ro[y.str[ptr_y - 1] - 1];
                  hm_y = m_y;
                  printf(" my:%2d", m_y);
               }
            }
            else if (hm_x < hm_y)
            {
               hm_y -= hm_x;
               ptr_x--;
               if (ptr_x >= 1)
               {
                  m_x /= ro[x.str[ptr_x - 1] - 1];
                  hm_x = m_x;
                  printf(" mx:%2d", m_x);
               }
            }
            else
            {
               ptr_x--;
               if (ptr_x >= 1)
               {
                  m_x /= ro[x.str[ptr_x - 1] - 1];
                  hm_x = m_x;
               }
               ptr_y--;
               if (ptr_y >= 1)
               {
                  m_y /= ro[y.str[ptr_y - 1] - 1];
                  hm_y = m_y;
                  printf(" my:%2d", m_y);
               }
            }
         }

         if (ende_y)
            lex = 0;   /*x>=y*/
         else if (ende_x)
            lex = 1;   /*x<y*/
         else
         {
            lex = syllable_table[y.str[ptr_y - 1] - F_CHAR]
              [x.str[ptr_x - 1] - F_CHAR];
            printf("  u:%c %c\n", y.str[ptr_y - 1], x.str[ptr_x - 1]);
         }
      }

      result = lex;
   }
   printf("\n");
   return (result);

   /*g_x=g_y dh lexical ordering entscheidet*/
   /*hm_x=hm_y*/
   /*hm_x=hm_y*/
}  /**ORDERING_TYPE_J01**/





show_rl_status()
{
   /*
i:=0;
for c:=f_char to l_char do
    begin
      write(c,' : ',rl_status[c],' | ');
      i:=i+1;
      if i=10 then begin i:=0;writeln; end;
    end;
writeln;
   */
}






clear_table(syllable_table)
   table syllable_table;
{
   char i;
   char j;
   short temp;
   short temp1;


   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      i = temp;
      for (temp1 = F_CHAR; temp1 <= L_CHAR; temp1++)
      {
         j = temp1;
         if (i == j)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
         else
            syllable_table[i - F_CHAR][j - F_CHAR] = -1;
      }
   }
}




clear_rl_status(rl_status)
   rl_status_typ rl_status;
{
   char i;
   short temp;


   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      i = temp;
      rl_status[i - F_CHAR] = 'u';
   }
   show_rl_status();
}








init_table(syllable_table, precedence)
   table syllable_table;
   two precedence;
{
   char i;
   char j;
   char forlim;
   char forlim1;


   clear_table(syllable_table);

   if (precedence == 2)
   {

      for (i = 'A'; i <= 'Y'; i++)
      {
         for (j = i + 1; j <= 'Z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'A'; i <= 'Z'; i++)
      {
         forlim1 = i;
         for (j = 'A'; j < forlim1; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = 'A'; i <= 'Z'; i++)
      {
         for (j = i + 32; j <= 'z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'B'; i <= 'Z'; i++)
      {
         forlim = i + 31;
         for (j = 'a'; j <= forlim; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = 'a'; i <= 'y'; i++)
      {
         for (j = i - 31; j <= 'Z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'a'; i <= 'z'; i++)
      {
         forlim = i - 32;
         for (j = 'A'; j <= forlim; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = 'a'; i <= 'y'; i++)
      {
         for (j = i + 1; j <= 'z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'a'; i <= 'z'; i++)
      {
         forlim = i;
         for (j = 'a'; j <= forlim; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = 'A'; i <= 'Z'; i++)
      {
         for (j = '0'; j <= '9'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'a'; i <= 'z'; i++)
      {
         for (j = '0'; j <= '9'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = '0'; i <= '9'; i++)
      {
         for (j = 'A'; j <= 'Z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = '0'; i <= '9'; i++)
      {
         for (j = 'a'; j <= 'z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = '0'; i <= '9'; i++)
      {
         for (j = i + 1; j <= '9'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = '0'; i <= '9'; i++)
      {
         forlim = i;
         for (j = '0'; j < forlim; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }
   }
   else
   {

      for (i = 'A'; i <= 'Y'; i++)
      {
         for (j = i + 1; j <= 'Z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = 'A'; i <= 'Z'; i++)
      {
         forlim = i;
         for (j = 'A'; j < forlim; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'A'; i <= 'Z'; i++)
      {
         for (j = 'a'; j <= 'z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = 'a'; i <= 'z'; i++)
      {
         for (j = 'A'; j <= 'Z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'a'; i <= 'y'; i++)
      {
         for (j = i + 1; j <= 'z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = 'a'; i <= 'z'; i++)
      {
         forlim = i;
         for (j = 'a'; j < forlim; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'A'; i <= 'Z'; i++)
      {
         for (j = '0'; j <= '9'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = 'a'; i <= 'z'; i++)
      {
         for (j = '0'; j <= '9'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }

      for (i = '0'; i <= '9'; i++)
      {
         for (j = 'A'; j <= 'Z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = '0'; i <= '9'; i++)
      {
         for (j = 'a'; j <= 'z'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = '0'; i <= '9'; i++)
      {
         for (j = i + 1; j <= '9'; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 0;
      }

      for (i = '0'; i <= '9'; i++)
      {
         forlim = i;
         for (j = '0'; j < forlim; j++)
            syllable_table[i - F_CHAR][j - F_CHAR] = 1;
      }
   }


}



init_rl_status(rl_status, d)
   rl_status_typ rl_status;
   char d;
{
   char c;
   short temp;

   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      c = temp;
      rl_status[c - F_CHAR] = d;
   }
   show_rl_status();
}






trans_huelle(syllable_table, ok)
   table syllable_table;
   boolean *ok;
{
   /*warshall-alg*/
   char i;
   char j;
   char k;
   short temp;
   short temp1;
   short temp2;


   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      k = temp;
      for (temp1 = F_CHAR; temp1 <= L_CHAR; temp1++)
      {
         i = temp1;
         for (temp2 = F_CHAR; temp2 <= L_CHAR; temp2++)
         {
            j = temp2;
            if (syllable_table[i - F_CHAR][k - F_CHAR] == 1
                && syllable_table[k - F_CHAR][j - F_CHAR] == 1)
            {
               if (syllable_table[i - F_CHAR][j - F_CHAR] == 0)
               {
                  *ok = false;
                  goto _Lstop;
               }
               syllable_table[i - F_CHAR][j - F_CHAR] = 1;
               syllable_table[j - F_CHAR][i - F_CHAR] = 0;
            }
         }
      }
   }
_Lstop: ;

}



















change_table(syllable_table, precedence_string_, length, ok)
   table syllable_table;
   field precedence_string_;
   int length;
   boolean *ok;
{  /**CHANGE_TABLE**/
   field precedence_string;
   integer i;
   table h_table;
   int forlim;
   int alpha1, alpha2;
   int omega;

   omega = sizeof( *syllable_table ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         h_table[alpha1][alpha2] = syllable_table[alpha1][alpha2];

   memcpy(precedence_string, precedence_string_, sizeof(field));
   forlim = length;
   for (i = 1; i < forlim; i++)
   {
      if (precedence_string[i - 1] != ORD_TR_SY
          && precedence_string[i] != ORD_TR_SY)
      {
         if (h_table[precedence_string[i - 1] - F_CHAR]
             [precedence_string[i] - F_CHAR] == 1
             || h_table[precedence_string[i - 1] - F_CHAR]
                [precedence_string[i] - F_CHAR] == -1)
         {
            h_table[precedence_string[i - 1] - F_CHAR]
              [precedence_string[i] - F_CHAR] = 1;
            h_table[precedence_string[i] - F_CHAR]
              [precedence_string[i - 1] - F_CHAR] = 0;
         }
         else
            *ok = false;
      }
   }  /*for*/
   if (*ok)
      trans_huelle(h_table, ok);
   if (*ok)
   {
      omega = sizeof( *h_table ) / sizeof( integer );
      for ( alpha1 = 0; alpha1 < omega; alpha1++ )
         for ( alpha2 = 0; alpha2 < omega; alpha2++ )
            syllable_table[alpha1][alpha2] = h_table[alpha1][alpha2];
   }
}  /**CHANGE_TABLE**/





/*

procedure CHANGE_TABLE(var syllable_table:table;precedence_string:field;
                           length:integer);

   var i,j  : integer;

   begin
   for i:=1 to length do
       for j:=i+1 to length do
           begin
           syllable_table[precedence_string[i],precedence_string[j]]:=1;
           syllable_table[precedence_string[j],precedence_string[i]]:=0;
           end;
   end;


*/




change_rl_status(rl_status, d, status_string_, length)
   rl_status_typ rl_status;
   char d;
   field status_string_;
   int length;
{
   field status_string;
   integer i;
   int forlim;

   memcpy(status_string, status_string_, sizeof(field));
   forlim = length;
   for (i = 0; i < forlim; i++)
      rl_status[status_string[i] - F_CHAR] = d;
   show_rl_status();
}






init_precedence_string(alphabet_, precedence_string, length, number)
   type_of_sigma alphabet_;
   field precedence_string;
   int *length;
   two number;
{
   type_of_sigma alphabet;
   integer i;
   integer j;
   field test_string;
   char c;

   P_setcpy(alphabet, alphabet_);
   memcpy(precedence_string,
     "                                                                                                                                                                                                                                                                ",
     sizeof(field));
   *length = 0;
   if (number == 1)
   {
      j = 1;
      for (c = L_CHAR; c >= F_CHAR; c--)
      {
         if (P_inset(c, alphabet))
         {
            precedence_string[j - 1] = c;
            j++;
            (*length)++;
         }
      }
   }
   else
   {
      memcpy(test_string,
        "AaBbCcDdEeFfGgHhIiJjKkLlMmNnOoPpQqRrSsTtUuVvWwXxYyZz0123456789                                                                                                                                                                                                  ",
        sizeof(field));
      j = 1;
      for (i = 0; i <= 61; i++)
      {
         if (P_inset(test_string[i], alphabet))
         {
            precedence_string[j - 1] = test_string[i];
            j++;
            (*length)++;
         }
      }
   }
}



wort rev(w)
   wort w;
{
   wort h_w;
   integer i;
   int forlim;

   h_w.length = w.length;
   forlim = w.length;
   for (i = 1; i <= forlim; i++)
      h_w.str[i - 1] = w.str[w.length - i];
   /*
       writeln('wort: ',w.str:w.length);
       writeln('rev-wort: ',h_w.str:h_w.length);
   */
   return (h_w);
}


/* Local variables for syllable_ordering1: */
struct LOC_syllable_ordering1 {
   integer (*syllable_table)[L_CHAR - F_CHAR + 1];
   regelmenge *set_of_rules;
} ;

/* Local variables for first_syllable: */
struct LOC_first_syllable {
   struct LOC_syllable_ordering1 *LINK;
} ;


korrig_maxis(maxis, m_letter, LINK)
   wort *maxis;
   char m_letter;
   struct LOC_first_syllable *LINK;
{  /**korrig_maxis**/
   integer l;
   boolean erledigt;
   int forlim;


   erledigt = false;
   forlim = maxis->length;
   for (l = 0; l < forlim; l++)
   {
      switch (LINK->LINK->syllable_table[maxis->str[l] - F_CHAR]
              [m_letter - F_CHAR])
      {

       case -1:
         /* blank case */
         break;

       case 0:
         maxis->str[l] = m_letter;
         erledigt = true;
         break;

       case 1:
         erledigt = true;
         break;
      }/*case*/
   }
   if (!erledigt)
   {
      maxis->length++;
      maxis->str[maxis->length - 1] = m_letter;
   }
}  /**korrig_maxis**/


int first_syllable(w1, w2, LINK)
   wort w1;
   wort w2;
   struct LOC_syllable_ordering1 *LINK;
{  /**FIRST_SYLLABLE**/
   struct LOC_first_syllable V;
   int result;
   integer length1;
   integer length2;
   char max_letter;
   integer max_pos1;
   integer max_pos2;
   integer number_max_letter1;
   integer number_max_letter2;
   integer i;
   wort maxis;
   boolean unvergl;

   boolean dummy3;
   boolean dummy4;
   int forlim;




   V.LINK = LINK;

   length1 = w1.length;
   length2 = w2.length;

   max_letter = *w1.str;
   max_pos1 = 1;
   number_max_letter1 = 1;
   memcpy(maxis.str,
     "                                                                                                                                                                                                                                                               ",
     sizeof(zkette));
   maxis.length = 0;
   unvergl = false;

   if (length1 > 1)
   {
      forlim = length1;
      for (i = 1; i < forlim; i++)
      {
         if (w1.str[i] == max_letter)
            number_max_letter1++;
         else
         {
            switch (LINK->syllable_table[w1.str[i] - F_CHAR]
                    [max_letter - F_CHAR])
            {

             case 0:
               /* blank case */
               break;

             case 1:
               max_letter = w1.str[i];
               max_pos1 = i + 1;
               number_max_letter1 = 1;
               break;

             case -1:
               korrig_maxis(&maxis, max_letter, &V);
               max_letter = w1.str[i];
               max_pos1 = i + 1;
               number_max_letter1 = 1;
               break;
            }/*case*/
         }
      }
   }

   max_pos2 = 0;
   number_max_letter2 = 0;
   forlim = length2;

   for (i = 1; i <= forlim; i++)
   {
      if (w2.str[i - 1] == max_letter)
      {
         number_max_letter2++;
         if (max_pos2 == 0)
            max_pos2 = i;
      }
      else
      {
         switch (LINK->syllable_table[w2.str[i - 1] - F_CHAR]
                 [max_letter - F_CHAR])
         {

          case 0:
            /* blank case */
            break;

          case 1:
            max_letter = w2.str[i - 1];
            max_pos2 = i;
            number_max_letter2 = 1;
            number_max_letter1 = 0;
            break;

          case -1:
            korrig_maxis(&maxis, max_letter, &V);
            max_letter = w2.str[i - 1];
            max_pos2 = i;
            number_max_letter2 = 1;
            number_max_letter1 = 0;
            break;
         }/*case*/
      }
   }
   forlim = maxis.length;

   for (i = 0; i < forlim; i++)
   {
      if (LINK->syllable_table[max_letter - F_CHAR]
          [maxis.str[i] - F_CHAR] != 1)
      {
         unvergl = true;
         break;
      }
   }
   if (unvergl)
   {
      if (incomp_pairs == 2 || incomp_pairs == 3 || no_ip_handling)
             /*st oder pp*/
                return (-1);
      else
      {
         handle_inc_pairs(w1, w2, incomp_pairs, function_g, 4,
                          LINK->syllable_table, LINK->set_of_rules,
                          &dummy3, &dummy4);
         return (first_syllable(w1, w2, LINK));
      }
   }
   else if (number_max_letter1 > number_max_letter2)
      return (1);
   else if (number_max_letter2 > number_max_letter1)
      return (0);
   else if (max_pos1 == 1)
      return (0);
   else if (max_pos2 == 1)
      return (1);
   else
      return (first_syllable(substr1(w1, 1, max_pos1 - 1),
                             substr1(w2, 1, max_pos2 - 1), LINK));




}  /**FIRST_SYLLABLE**/





int syllable_ordering1(w2, w1, syllable_table_, set_of_rules_)
   wort w2;
   wort w1;
   table syllable_table_;
   regelmenge *set_of_rules_;
{  /**SYLLABLE_ORDERING1**/
   struct LOC_syllable_ordering1 V;
   integer length1;
   integer length2;
   integer min_length;
   integer pos;

















   V.syllable_table = syllable_table_;
   V.set_of_rules = set_of_rules_;

   if (lex_ord_dir == 2)
   {   /*von rechts nach links*/
      w1 = rev(w1);
      w2 = rev(w2);
   }

   length1 = w1.length;
   length2 = w2.length;

   if (length1 == 0)
      return (0);
   else if (length2 == 0)
      return (1);
   else
   {
      if (length1 > length2)
         min_length = length2;
      else
         min_length = length1;

      pos = 1;

      while (w1.str[pos - 1] == w2.str[pos - 1] && pos < min_length)
         pos++;
      if (pos == min_length)
      {
         if (w1.str[pos - 1] == w2.str[pos - 1])
            pos++;
      }

      if (pos > min_length)
      {
         if (pos > length1)
            return (0);
         else
            return (1);
      }
      else  /* 1<=pos<=min_length */
         return (first_syllable(substr1(w1, pos, length1 - pos + 1),
                                substr1(w2, pos, length2 - pos + 1),
                                &V));

   }
}  /**SYLLABLE_ORDERING1**/


/* Local variables for syllable_ordering: */
struct LOC_syllable_ordering {
   integer (*syllable_table)[L_CHAR - F_CHAR + 1];
   regelmenge *set_of_rules;
   wort w3;
   wort w4;
} ;

/* Local variables for first_syllable_x: */
struct LOC_first_syllable_x {
   struct LOC_syllable_ordering *LINK;
} ;


korrig_maxis_x(maxis, m_letter, LINK)
   wort *maxis;
   char m_letter;
   struct LOC_first_syllable_x *LINK;
{  /**korrig_maxis**/
   integer l;
   boolean erledigt;
   int forlim;


   erledigt = false;
   forlim = maxis->length;
   for (l = 0; l < forlim; l++)
   {
      switch (LINK->LINK->syllable_table[maxis->str[l] - F_CHAR]
              [m_letter - F_CHAR])
      {

       case -1:
         /* blank case */
         break;

       case 0:
         maxis->str[l] = m_letter;
         erledigt = true;
         break;

       case 1:
         erledigt = true;
         break;
      }/*case*/
   }
   if (!erledigt)
   {
      maxis->length++;
      maxis->str[maxis->length - 1] = m_letter;
   }
}  /**korrig_maxis**/


int first_syllable_x(w1, w2, LINK)
   wort w1;
   wort w2;
   struct LOC_syllable_ordering *LINK;
{  /**FIRST_SYLLABLE**/
   struct LOC_first_syllable_x V;
   int result;
   integer length1;
   integer length2;
   char max_letter;
   integer max_pos_l1;
   integer max_pos_l2;
   integer max_pos_r1;
   integer max_pos_r2;
   integer number_max_letter1;
   integer number_max_letter2;
   integer i;
   wort maxis;
   boolean unvergl;
   boolean dummy3;
   boolean dummy4;
   int forlim;




   V.LINK = LINK;

   length1 = w1.length;
   length2 = w2.length;

   max_letter = *w1.str;
   max_pos_l1 = 1;
   max_pos_r1 = 1;
   number_max_letter1 = 1;
   memcpy(maxis.str,
     "                                                                                                                                                                                                                                                               ",
     sizeof(zkette));
   maxis.length = 0;
   unvergl = false;

   if (length1 > 1)
   {
      forlim = length1;
      for (i = 2; i <= forlim; i++)
      {
         if (w1.str[i - 1] == max_letter)
         {
            number_max_letter1++;
            max_pos_r1 = i;
         }
         else
         {
            switch (LINK->syllable_table[w1.str[i - 1] - F_CHAR]
                    [max_letter - F_CHAR])
            {

             case 0:
               /* blank case */
               break;

             case 1:
               max_letter = w1.str[i - 1];
               max_pos_l1 = i;
               max_pos_r1 = i;
               number_max_letter1 = 1;
               break;

             case -1:
               korrig_maxis_x(&maxis, max_letter, &V);
               max_letter = w1.str[i - 1];
               max_pos_l1 = i;
               max_pos_r1 = i;
               number_max_letter1 = 1;
               break;
            }/*case*/
         }
      }
   }

   max_pos_l2 = 0;
   max_pos_r2 = 0;
   number_max_letter2 = 0;
   forlim = length2;

   for (i = 1; i <= forlim; i++)
   {
      if (w2.str[i - 1] == max_letter)
      {
         number_max_letter2++;
         if (max_pos_l2 == 0)
            max_pos_l2 = i;
         max_pos_r2 = i;
      }
      else
      {
         switch (LINK->syllable_table[w2.str[i - 1] - F_CHAR]
                 [max_letter - F_CHAR])
         {

          case 0:
            /* blank case */
            break;

          case 1:
            max_letter = w2.str[i - 1];
            max_pos_l2 = i;
            max_pos_r2 = i;
            number_max_letter2 = 1;
            number_max_letter1 = 0;
            break;

          case -1:
            korrig_maxis_x(&maxis, max_letter, &V);
            max_letter = w2.str[i - 1];
            max_pos_l2 = i;
            max_pos_r2 = i;
            number_max_letter2 = 1;
            number_max_letter1 = 0;
            break;
         }/*case*/
      }
   }
   forlim = maxis.length;

   for (i = 0; i < forlim; i++)
   {
      if (LINK->syllable_table[max_letter - F_CHAR]
          [maxis.str[i] - F_CHAR] != 1)
      {
         unvergl = true;
         break;
      }
   }
   if (unvergl)
   {
      if (incomp_pairs == 2 || incomp_pairs == 3 || no_ip_handling)
             /*st oder pp*/
                return (-1);
      else
      {
         handle_inc_pairs(w1, w2, incomp_pairs, function_g, 4,
                          LINK->syllable_table, LINK->set_of_rules,
                          &dummy3, &dummy4);
         return (first_syllable_x(w1, w2, LINK));
      }
   }

   if (number_max_letter1 > number_max_letter2)
      return (1);
   if (number_max_letter2 > number_max_letter1)
      return (0);

   switch (rl_status[max_letter - F_CHAR])
   {

    case 'l':
      if (max_pos_l1 == 1)
         result = 0;
      else if (max_pos_l2 == 1)
         result = 1;
      else
      {
         while (w1.str[max_pos_l1 - 2] == w2.str[max_pos_l2 - 2])
         {
            max_pos_l1--;
            max_pos_l2--;
         }
         LINK->w3 = substr1(w1, 1, max_pos_l1 - 1);
         LINK->w4 = substr1(w2, 1, max_pos_l2 - 1);
         /*writeln('2 ',w3.str:w3.length,'   ',w4.str:w4.length);*/
         if (max_pos_l1 == 1)
            result = 0;
         else if (max_pos_l2 == 1)
            result = 1;
         else
            result = first_syllable_x(substr1(w1, 1, max_pos_l1 - 1),
                                      substr1(w2, 1, max_pos_l2 - 1),
                                      LINK);
      }
      break;

    case 'r':
      if (max_pos_r1 == length1)
         result = 0;
      else if (max_pos_r2 == length2)
         result = 1;
      else
      {
         while (w1.str[max_pos_r1] == w2.str[max_pos_r2])
         {
            max_pos_r1++;
            max_pos_r2++;
         }
         LINK->w3 = substr1(w1, max_pos_r1 + 1, length1 - max_pos_r1);
         LINK->w4 = substr1(w2, max_pos_r2 + 1, length2 - max_pos_r2);
         /*writeln('3 ',w3.str:w3.length,'   ',w4.str:w4.length);*/
         if (max_pos_r1 == length1)
            result = 0;
         else if (max_pos_r2 == length2)
            result = 1;
         else
            result = first_syllable_x(
                substr1(w1, max_pos_r1 + 1, length1 - max_pos_r1),
                substr1(w2, max_pos_r2 + 1, length2 - max_pos_r2),
                LINK);
      }

      break;

    case 'u':

      if (incomp_pairs == 2 || incomp_pairs == 3 || no_ip_handling)
      {   /*st oder pp*/
         result = -1;
         /*rl_status[max_letter] :='l';
         FIRST_SYLLABLE:=FIRST_SYLLABLE(w1,w2);*/
      }
      else
      {
         handle_no_status(rl_status, max_letter, incomp_pairs,
                          function_g, 4, LINK->syllable_table,
                          LINK->set_of_rules, &dummy3, &dummy4);
         result = first_syllable_x(w1, w2, LINK);
      }

      break;
   }/*case*/
   return (result);
}  /**FIRST_SYLLABLE**/










int syllable_ordering(w2, w1, syllable_table_, set_of_rules_)
   wort w2;
   wort w1;
   table syllable_table_;
   regelmenge *set_of_rules_;
{  /**SYLLABLE_ORDERING**/
   struct LOC_syllable_ordering V;
   integer length1;
   integer length2;
   integer min_length;
   integer pos1;
   integer pos2;

















   V.syllable_table = syllable_table_;
   V.set_of_rules = set_of_rules_;

   length1 = w1.length;
   length2 = w2.length;

   if (length1 == 0)
      return (0);
   else if (length2 == 0)
      return (1);
   else
   {
      if (length1 > length2)
         min_length = length2;
      else
         min_length = length1;

      pos1 = 1;
      while (w1.str[pos1 - 1] == w2.str[pos1 - 1] && pos1 < min_length)
         pos1++;
      if (pos1 == min_length)
      {
         if (w1.str[pos1 - 1] == w2.str[pos1 - 1])
            pos1++;
      }

      if (pos1 > min_length)
      {
         if (pos1 > length1)
            return (0);
         else
            return (1);
      }
      else
      {  /* 1<=pos1<=min_length */
         pos2 = 0;
         while (w1.str[length1 - pos2 - 1] == w2.str[length2 - pos2 - 1]
                && pos2 < min_length - pos1)
            pos2++;
         if (pos2 == min_length - pos1)
         {
            if (w1.str[length1 - pos2 - 1] == w2.str[length2 - pos2 - 1])
               pos2++;
         }

         if (pos2 >= min_length)
         {
            if (pos2 >= length1)
               return (0);
            else
               return (1);
         }
         else
         {  /* 0<=pos2<=(min_length-1) */
            V.w3 = substr1(w1, pos1, length1 - pos1 - pos2 + 1);
            V.w4 = substr1(w2, pos1, length2 - pos1 - pos2 + 1);
            /*              writeln(w3.str:w3.length,'<    ',w4.str:w4.length,'<');         */

            if (pos1 + pos2 > length1)
               return (0);
            else if (pos1 + pos2 > length2)
               return (1);
            else
               return (first_syllable_x(
                         substr1(w1, pos1, length1 - pos1 - pos2 + 1),
                         substr1(w2, pos1, length2 - pos1 - pos2 + 1),
                         &V));
         }
      }
   }
}  /**SYLLABLE_ORDERING**/




























/*#############################################################################*/
/*#  Schnittstelle des Moduls                                                 #*/
/*#  Auswahlfunktion SMALLER,                                                 #*/
/*#  Funktion EQUAL               :                                           #*/
/*#############################################################################*/

int smaller(otype, x, y, g_, syllable_table, set_of_rules)
   int otype;
   wort x;
   wort y;
   g_type g_;
   table syllable_table;
   regelmenge *set_of_rules;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                    called_by : many procedures          **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : otype,x,y,g                                          **/
   /**                                                                   **/
   /**     -glob. : function ORDERING_TYPE_I,                            **/
   /**              function ORDERING_TYPE_II,                           **/
   /**              function ORDERING_TYPE_III                           **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /** SMALLER = 1    <==> x < y  bezgl. Ordnung 'otype'                 **/
   /** SMALLER = 0    <==> x >= y bezgl. Ordnung 'otype'                 **/
   /** SMALLER =-1    <==> x , y  unvergleichbar bezgl. Ordnung 'otype'  **/
   /**                                                                   **/
   /***********************************************************************/
   int result;
   g_type g;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      g[alpha] = g_[alpha];

   switch (otype)
   {

    case 1:
      result = ordering_type_i(x, y, syllable_table);
      break;

    case 2:
      result = ordering_type_ii(x, y);
      break;

    case 3:
      result = ordering_type_iii(x, y, g, syllable_table);
      break;

    case 4:
      result = syllable_ordering(x, y, syllable_table, set_of_rules);
      break;

    case 5:
      result = ordering_type_jo(x, y, g, syllable_table);
      break;
   }

   return (result);
}



boolean equal(x, y)
   wort x;
   wort y;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                    called_by : many procedures          **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : x,y                                                  **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /** EQUAL = true <==> x = y                                           **/
   /**                                                                   **/
   /***********************************************************************/
   if (x.length == y.length)
      return (memcmp(x.str, y.str, sizeof(kurz_zkette)) == 0);
   else
      return (false);
}


/*############################################################################*/



/* End. */
