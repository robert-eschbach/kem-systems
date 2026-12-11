/* Output from p2c, the Pascal-to-C translator */
/* From input file "zkette.pas" */


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"


wort conc1(w1, w2)
   wort w1;
   wort w2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2                                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : CONC1 liefert die Konkatenation von w1 und w2.      **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   wort result;
   integer i;
   integer l;
   int forlim;

   l = w1.length + w2.length;
   if (l > MAXLENG)
   {
      printf("\n  ---> ERROR: Wordlength > %5d\n\n", MAXLENG);
      l = MAXLENG;
   }
   memcpy(result.str, w1.str, sizeof(zkette));
   forlim = l;
   for (i = w1.length; i < forlim; i++)
      result.str[i] = w2.str[i - w1.length];
   result.length = l;
   return (result);
}  /*conc1*/


wort conc2(w1, w2_, le)
   wort w1;
   zkette w2_;
   int le;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2,le                                             **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : CONC2 liefert die Konkatenation von w1 und w2.      **/
   /** -----------   le = Laenge von w2.                                 **/
   /**                                                                   **/
   /***********************************************************************/
   wort result;
   zkette w2;
   integer i;
   integer l;
   int forlim;

   memcpy(w2, w2_, sizeof(zkette));
   l = w1.length + le;
   if (l > MAXLENG)
   {
      printf("\n  ---> ERROR: Wordlength > %5d\n\n", MAXLENG);
      l = MAXLENG;
   }
   memcpy(result.str, w1.str, sizeof(zkette));
   forlim = l;
   for (i = w1.length; i < forlim; i++)
      result.str[i] = w2[i - w1.length];
   result.length = l;
   return (result);
}  /*conc2*/


wort conc3(w1_, le, w2)
   zkette w1_;
   int le;
   wort w2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2,le                                             **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : CONC3 liefert die Konkatenation von w1 und w2.      **/
   /** -----------   le = Laenge von w1.                                 **/
   /**                                                                   **/
   /***********************************************************************/
   wort result;
   zkette w1;
   integer i;
   integer l;
   int forlim;

   memcpy(w1, w1_, sizeof(zkette));
   l = le + w2.length;
   if (l > MAXLENG)
   {
      printf("\n  ---> ERROR: Wordlength > %5d\n\n", MAXLENG);
      l = MAXLENG;
   }
   memcpy(result.str, w1, sizeof(zkette));
   forlim = l;
   for (i = le; i < forlim; i++)
      result.str[i] = w2.str[i - le];
   result.length = l;
   return (result);
}  /*conc3*/


wort conc4(w1_, le1, w2_, le2)
   zkette w1_;
   int le1;
   zkette w2_;
   int le2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2,le1,le2                                        **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : CONC4 liefert die Konkatenation von w1 und w2.      **/
   /** -----------   le1 = Laenge vo w1. le2 = Laenge vo w2.             **/
   /**                                                                   **/
   /***********************************************************************/
   wort result;
   zkette w1;
   zkette w2;
   integer i;
   integer l;
   int forlim;

   memcpy(w1, w1_, sizeof(zkette));
   memcpy(w2, w2_, sizeof(zkette));
   l = le1 + le2;
   if (l > MAXLENG)
   {
      printf("\n  ---> ERROR: Wordlength > %5d\n\n", MAXLENG);
      l = MAXLENG;
   }
   memcpy(result.str, w1, sizeof(zkette));
   forlim = l;
   for (i = le1; i < forlim; i++)
      result.str[i] = w2[i - le1];
   result.length = l;
   return (result);
}  /*conc4*/


wort conc5(w1, w2)
   wort w1;
   char w2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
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
   /** description : CONC5 liefert die Konkatenation von w1 und w2.      **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   wort result;

   if (w1.length >= MAXLENG)
   {
      printf("\n  ---> ERROR: Wordlength > %5d\n\n", MAXLENG);
      return (w1);
   }
   memcpy(result.str, w1.str, sizeof(zkette));
   result.str[w1.length] = w2;
   result.length = w1.length + 1;
   return (result);
}  /*conc5*/


wort generiere_wort(l, s_)
   int l;
   zkette s_;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :  l,s                                                 **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : GENERIERE_WORT liefert zu s vom Typ zkette und      **/
   /** -----------   l ein Ergebniswort vom Typ wort.                    **/
   /**                                                                   **/
   /***********************************************************************/
   wort result;
   zkette s;

   memcpy(s, s_, sizeof(zkette));
   memcpy(result.str, s, sizeof(zkette));
   result.length = l;
   return (result);
}  /*generiere_wort*/


wort substr1(w, wo, wieviel)
   wort w;
   int wo;
   int wieviel;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w,wo,wieviel                                         **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : SUBSTR1 liefert ein Teilwort von w, beginnend von   **/
   /** -----------   der Stelle wo werden wieviel Buchstaben geliefert.  **/
   /**               Sonderfaelle:                                       **/
   /**                 (wo > w.length) or (wo < 1) or (wieviel < 1)      **/
   /**                    --> substr1 = leeres wort                      **/
   /**                 wo + wieviel -1 > w.length                        **/
   /**                    --> substr1 liefert das Ende von w ab wo.      **/
   /**                                                                   **/
   /***********************************************************************/
   wort result;
   integer i;
   integer l;
   int forlim;

   if (wo > w.length || wo < 1 || wieviel < 1)
   {
      memcpy(result.str,
        "                                                                                                                                                                                                                                                               ",
        sizeof(zkette));
      result.length = 0;
   }
   else
   {
      memcpy(result.str,
        "                                                                                                                                                                                                                                                               ",
        sizeof(zkette));
      wo--;   /* erspart arithm. Operationen */
      l = wo + wieviel;
      if (l > w.length)
         l = w.length;
      forlim = l - wo;
      for (i = 0; i < forlim; i++)
         result.str[i] = w.str[wo + i];
      result.length = l - wo;
   }
   return (result);
}  /*substr1*/



wort substr2(w_, wo, wieviel)
   field w_;
   int wo;
   int wieviel;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w,wo,wieviel                                         **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : SUBSTR2 liefert ein Teilwort von w, beginnend von   **/
   /** -----------   der Stelle wo werden wieviel Buchstaben geliefert.  **/
   /**               Sonderfaelle:                                       **/
   /**                 (wo > length(w)) or (wo < 1) or (wieviel < 1)     **/
   /**                    --> substr2 = leeres wort                      **/
   /**                 wo + wieviel -1 > length(w)                       **/
   /**                    --> substr2 liefert das Ende von w ab wo.      **/
   /**                                                                   **/
   /***********************************************************************/
   wort result;
   field w;
   integer i;
   integer l;
   integer len;
   int forlim;

   memcpy(w, w_, sizeof(field));

   len = 1;
   for (i = MAXLENG + 1; i >= 1; i--)
   {
      if (w[i - 1] != ' ')
      {
         len = i;
         break;
      }
   }
   if (len == 1 && *w == ' ')
      len = 0;

   if (wo > len || wo < 1 || wieviel < 1)
   {
      memcpy(result.str,
        "                                                                                                                                                                                                                                                               ",
        sizeof(zkette));
      result.length = 0;
   }
   else
   {
      memcpy(result.str,
        "                                                                                                                                                                                                                                                               ",
        sizeof(zkette));
      wo--;   /* erspart arithm. Operationen */
      l = wo + wieviel;
      if (l > len)
         l = len;
      forlim = l - wo;
      for (i = 0; i < forlim; i++)
         result.str[i] = w[wo + i];
      result.length = l - wo;
   }
   return (result);
}  /*substr2*/


char *substr3(result, w_, wo, wieviel)
   f_n_type result;
   f_n_type w_;
   int wo;
   int wieviel;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w,wo,wieviel                                         **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : SUBSTR3 liefert ein Teilwort von w, beginnend von   **/
   /** -----------   der Stelle wo werden wieviel Buchstaben geliefert.  **/
   /**               Sonderfaelle:                                       **/
   /**                 (wo > length(w)) or (wo < 1) or (wieviel < 1)     **/
   /**                    --> substr3 = leeres wort                      **/
   /**                 wo + wieviel -1 > length(w)                       **/
   /**                    --> substr3 liefert das Ende von w ab wo.      **/
   /**                                                                   **/
   /***********************************************************************/
   f_n_type w;
   integer i;
   integer l;
   integer len;
   int forlim;

   memcpy(w, w_, sizeof(f_n_type));

   len = 1;
   for (i = 63; i >= 1; i--)
   {
      if (w[i - 1] != ' ')
      {
         len = i;
         break;
      }
   }
   if (len == 1 && *w == ' ')
      len = 0;

   if (wo > len || wo < 1 || wieviel < 1)
      return (memcpy(result,
          "                                                               ",
          sizeof(f_n_type)));
   memcpy(result,
     "                                                               ",
     sizeof(f_n_type));
   wo--;   /* erspart arithm. Operationen */
   l = wo + wieviel;
   if (l > len)
      l = len;
   forlim = l - wo;
   for (i = 0; i < forlim; i++)
      result[i] = w[wo + i];
   return (result);
}  /*substr3*/



char *substr4(result, w_, wo, wieviel)
   f_n_type result;
   field w_;
   int wo;
   int wieviel;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w,wo,wieviel                                         **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : SUBSTR4 liefert ein Teilwort von w, beginnend von   **/
   /** -----------   der Stelle wo werden wieviel Buchstaben geliefert.  **/
   /**               Sonderfaelle:                                       **/
   /**                 (wo > length(w)) or (wo < 1) or (wieviel < 1)     **/
   /**                    --> substr4 = leeres wort                      **/
   /**                 wo + wieviel -1 > length(w)                       **/
   /**                    --> substr4 liefert das Ende von w ab wo.      **/
   /**                                                                   **/
   /***********************************************************************/
   field w;
   integer i;
   integer l;
   integer len;
   int forlim;

   memcpy(w, w_, sizeof(field));

   len = 1;
   for (i = MAXLENG + 1; i >= 1; i--)
   {
      if (w[i - 1] != ' ')
      {
         len = i;
         break;
      }
   }
   if (len == 1 && *w == ' ')
      len = 0;

   if (wo > len || wo < 1 || wieviel < 1)
      return (memcpy(result,
          "                                                               ",
          sizeof(f_n_type)));
   memcpy(result,
     "                                                               ",
     sizeof(f_n_type));
   wo--;   /* erspart arithm. Operationen */
   l = wo + wieviel;
   if (l > len)
      l = len;
   forlim = l - wo;
   for (i = 0; i < forlim; i++)
      result[i] = w[wo + i];
   return (result);
}  /*substr4*/


int index1(w1, w2)
   wort w1;
   wort w2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2                                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : INDEX1 liefert die Position, ab der w2 Teilwort     **/
   /** -----------   von w1 ist. Die Suche geht dabei von links nach     **/
   /**               rechts.                                             **/
   /**               Sonderfaelle:                                       **/
   /**                 w2 = leeres Wort         --> index1 = 1           **/
   /**                 length(w2) > length(w1)  --> index1 = 0           **/
   /**                 w2 nicht Teilwort von w1 --> index1 = 0           **/
   /**                                                                   **/
   /***********************************************************************/
   int result;
   integer i;
   integer d;
   integer j;
   boolean gefunden;
   int forlim;

   if (w2.length > w1.length)
      return (0);
   else if (w2.length == 0)
      return (1);
   else
   {
      gefunden = false;
      forlim = w1.length - w2.length;
      for (i = 0; i <= forlim; i++)
      {
         j = 1;
         while (w2.str[j - 1] == w1.str[i + j - 1] && j <= w2.length)
            j++;
         if (j > w2.length)
         {
            gefunden = true;
            d = i + 1;
            break;
         }
      }
      if (gefunden)
         return (d);
      else
         return (0);
   }
}  /*index1*/


int index1_r(w1, w2)
   wort w1;
   wort w2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2                                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : INDEX1_R liefert die Position, ab der w2 Teilwort   **/
   /** -----------   von w1 ist. Die Suche geht dabei von rechts nach    **/
   /**               links.                                              **/
   /**               Sonderfaelle:                                       **/
   /**                 w2 = leeres Wort         --> index1_r = 1         **/
   /**                 length(w2) > length(w1)  --> index1_r = 0         **/
   /**                 w2 nicht Teilwort von w1 --> index1_r = 0         **/
   /**                                                                   **/
   /***********************************************************************/
   int result;
   integer i;
   integer d;
   integer j;
   boolean gefunden;

   if (w2.length > w1.length)
      return (0);
   else if (w2.length == 0)
      return (1);
   else
   {
      gefunden = false;
      for (i = w1.length - w2.length; i >= 0; i--)
      {
         j = 1;
         while (w2.str[j - 1] == w1.str[i + j - 1] && j <= w2.length)
            j++;
         if (j > w2.length)
         {
            gefunden = true;
            d = i + 1;
            break;
         }
      }
      if (gefunden)
         return (d);
      else
         return (0);
   }
}  /*index1_r*/




int index1_s(w1, w2, ab, bis)
   wort w1;
   wort w2;
   int ab;
   int bis;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2,ab                                             **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : INDEX1_S liefert die Position, ab der w2 Teilwort   **/
   /** -----------   von w1 ist, fruhestens ab Stelle ab, spaetestens    **/
   /**               ab bis.                                             **/
   /**               Sonderfaelle:                                       **/
   /**               w2 = leeres Wort                  --> index1_s = ab **/
   /**               length(w2) > length(w1) - ab + 1  --> index1_s = 0  **/
   /**               ab < 1                            --> index1_s = 0  **/
   /**               bis < ab                          --> index1_s = 0  **/
   /**               w2 nicht Teilwort von w1 ab ab                      **/
   /**                                      bis bis    --> index1_s = 0  **/
   /**                                                                   **/
   /***********************************************************************/
   int result;
   integer i;
   integer d;
   integer j;
   boolean gefunden;
   int forlim;

   if (w2.length > w1.length - ab + 1 || ab < 1 || bis < ab)
      return (0);
   else if (w2.length == 0)
      return (ab);
   else
   {
      if (bis > w1.length - w2.length + 1)
         bis = w1.length - w2.length + 1;
      gefunden = false;
      forlim = bis;
      for (i = ab - 1; i < forlim; i++)
      {
         j = 1;
         while (w2.str[j - 1] == w1.str[i + j - 1] && j <= w2.length)
            j++;
         if (j > w2.length)
         {
            gefunden = true;
            d = i + 1;
            break;
         }
      }
      if (gefunden)
         return (d);
      else
         return (0);
   }
}  /*index1_s*/




int index2(w1_, w2)
   f_n_type w1_;
   char w2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2                                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : INDEX2 liefert die Position, ab der w2 Teilwort     **/
   /** -----------   von w2 ist.                                         **/
   /**               Sonderfaelle:                                       **/
   /**                 length(w2) > length(w1)  --> index4 = 0           **/
   /**                 w2 nicht Teilwort von w1 --> index2 = 0           **/
   /**                                                                   **/
   /***********************************************************************/
   int result;
   f_n_type w1;
   integer i;
   integer d;
   boolean gefunden;


   memcpy(w1, w1_, sizeof(f_n_type));
   gefunden = false;
   for (i = 1; i <= 63; i++)
   {
      if (w1[i - 1] == w2)
      {
         gefunden = true;
         d = i;
         break;
      }
   }
   if (gefunden)
      return (d);
   else
      return (0);
}  /*index2*/



int index3(w1_, w2)
   field w1_;
   char w2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2                                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : INDEX3 liefert die Position, ab der w2 Teilwort     **/
   /** -----------   von w1 ist.                                         **/
   /**               Sonderfaelle:                                       **/
   /**                 length(w2) > length(w1)  --> index3 = 0           **/
   /**                 w2 nicht Teilwort von w1 --> index3 = 0           **/
   /**                                                                   **/
   /***********************************************************************/
   int result;
   field w1;
   integer i;
   integer d;
   boolean gefunden;


   memcpy(w1, w1_, sizeof(field));
   gefunden = false;
   for (i = 1; i <= MAXLENG + 1; i++)
   {
      if (w1[i - 1] == w2)
      {
         gefunden = true;
         d = i;
         break;
      }
   }
   if (gefunden)
      return (d);
   else
      return (0);
}  /*index3*/


int index4(w1, w2)
   wort w1;
   char w2;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : w1,w2                                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : INDEX4 liefert die Position, ab der w2 Teilwort     **/
   /** -----------   von w1 ist.                                         **/
   /**               Sonderfaelle:                                       **/
   /**                 length(w2) > length(w1)  --> index4 = 0           **/
   /**                 w2 nicht Teilwort von w1 --> index4 = 0           **/
   /**                                                                   **/
   /***********************************************************************/
   int result;
   integer i;
   integer d;
   boolean gefunden;
   int forlim;


   if (1 > w1.length)
      return (0);
   else
   {
      gefunden = false;
      forlim = w1.length;
      for (i = 1; i <= forlim; i++)
      {
         if (w1.str[i - 1] == w2)
         {
            gefunden = true;
            d = i;
            break;
         }
      }
      if (gefunden)
         return (d);
      else
         return (0);
   }
}  /*index4*/



int laenge(s_)
   zkette s_;
{
   zkette s;
   integer i;

   memcpy(s, s_, sizeof(zkette));
   i = 0;
   while (s[i] != ' ')
      i++;
   return (i);
}


/*

  begin
   a:=generiere_wort(3,'mar');
   b:=generiere_wort(3,'tin');
   c:=conc1(a,b);
   d:=substr1(c,2,3);
   e:=substr1(c,5,7);
   f:=substr1(c,9,9);

   writeln(a.str:-1,'<',a.length);writeln(a.str:a.length,'<',a.length);
   writeln(b.str,b.length);
   writeln(c.str,c.length);
   writeln(d.str,d.length);
   writeln(e.str,e.length);
   writeln(f.str,f.length);

   readln(a.str);a.length:=6;
   writeln(a.str,a.length);

   b:=conc2(a,' buchheit',9);
   writeln(b.str,b.length);

   b:=conc3('buchheit ',9,a);
   writeln(b.str,b.length);

   b:=conc4('martin',6,' buchheit',9);
   writeln(b.str,b.length);

   writeln('-------------------------------------------');

   f1:='gartenhaus';
   a:=substr2(f1,2,4); writeln(a.str:a.length,'<',a.length);
   a:=substr2(f1,2,14); writeln(a.str:a.length,'<',a.length);
   a:=substr2(f1,12,4); writeln(a.str:a.length,'<',a.length);
   a:=substr2(f1,-2,4); writeln(a.str:a.length,'<',a.length);

   writeln('-------------------------------------------');

   fn1:='gartenhaus';
   fn2:=substr3(fn1,2,4); writeln(fn2:-1,'<');
   fn2:=substr3(fn1,2,14); writeln(fn2:-1,'<');
   fn2:=substr3(fn1,12,4); writeln(fn2:-1,'<');
   fn2:=substr3(fn1,-2,4); writeln(fn2:-1,'<');

   writeln('-------------------------------------------');

   f1:='gartenhaus';
   fn2:=substr4(f1,2,4); writeln(fn2:-1,'<');
   fn2:=substr4(f1,2,14); writeln(fn2:-1,'<');
   fn2:=substr4(f1,12,4); writeln(fn2:-1,'<');
   fn2:=substr4(f1,-2,4); writeln(fn2:-1,'<');

   writeln('-------------------------------------------');

   a.str:='hans';a.length:=4;
   b.str:='an';b.length:=2;
   c.str:='emilie';c.length:=6;
   d.str:='';d.length:=0;

   writeln(index1(a,b),index1(a,c),index1(a,d));


   writeln('-------------------------------------------');

   c1:='a';c2:='x';
   f1:='hansa';fn1:='bbbbbbba';

   writeln(index2(fn1,c1),index2(fn1,c2));
   writeln(index3(f1,c1),index3(f1,c2));
   writeln(index4(a,c1),index4(a,c2));

  end.
  */



/* End. */
