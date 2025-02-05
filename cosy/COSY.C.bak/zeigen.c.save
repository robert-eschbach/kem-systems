/* Output from p2c, the Pascal-to-C translator */
/* From input file "zeigen.pas" */


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"


zeige_str_wort(w_)
   char w_[MAXLENG + 1];
{
   char w[MAXLENG + 1];

   strcpy(w, w_);
   printf("%s", w);
}


zeige_str_maxf(smf)
   str_maxf smf;
{
   printf("maxf: ");
   zeige_str_wort(smf.w);
   printf("  bst: %12d\n", smf.anz_bst);
}


zeige_list_of_str_maxf(smfl)
   str_maxf *smfl;
{
   printf("maxform-liste:\n");
   while (smfl != NULL)
   {
      zeige_str_maxf(*smfl);
      smfl = smfl->next_x;
   }
   printf("\n");
}


zeige_mischf_elem(mife)
   mischf_elem mife;
{
   printf("mischf: %s  ", mife.mischform);
   if (mife.passende_mf != NULL)
      printf("zeigt auf: %s\n", mife.passende_mf->w);
}


zeige_mischf_liste(mifl)
   mischf_elem *mifl;
{
   mischf_elem *mifl1;

   printf("mischformliste:\n");
   mifl1 = mifl;
   if (mifl != NULL)
   {
      do
      {
         zeige_mischf_elem(*mifl);
         mifl = mifl->next_x;
      } while (mifl != mifl1);
      printf("\n");
   }
}


zeige_mf_liste(mfl)
   mf_elem *mfl;
{
   integer i;

   i = 1;
   while (mfl != NULL)
   {
      printf("%d-te mischformliste:\n", i);
      zeige_mischf_liste(mfl->passende);
      mfl = mfl->next_x;
      i++;
   }
}


zeige_r_bereich_liste(rbl)
   r_bereich_elem *rbl;
{
   integer j;
   r_bereich_elem *rbl1;

   j = 1;
   rbl1 = rbl;
   printf("b-c-liste:\n");
   if (rbl != NULL)
   {
      do
      {
         printf("%d-te regel:\n", j);
         printf("regel: %.*s --> %.*s\n",
                rbl->regel_x->r.links.length,
                rbl->regel_x->r.links.str,
                rbl->regel_x->r.rechts.length,
                rbl->regel_x->r.rechts.str);
         printf("links-passende:\n");
         zeige_mf_liste(rbl->l_passende);
         printf("rechts-passende:\n");
         zeige_mf_liste(rbl->r_passende);
         rbl = rbl->next_x;
         j++;
      } while (rbl != rbl1);
   }
}



/* End. */
