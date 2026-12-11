/* Output from p2c, the Pascal-to-C translator */
/* From input file "speicher.pas" */


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"


regelmenge *freiliste = NULL;
str_maxf *str_maxf_freil = NULL;
r_bereich_elem *r_bereich_freil = NULL;
mf_elem *mf_freil = NULL;
mischf_elem *mischf_freil = NULL;
t_mf_block *t_mf_block_freil = NULL;
t_reg *t_reg_freil = NULL;
t_sub_hypo *t_sub_hypo_freil = NULL;
t_hypothesis *t_hypothesis_freil = NULL;



frei(r_ptr)
   regelmenge *r_ptr;
{
   r_ptr->next_x = freiliste;
   freiliste = r_ptr;
}


frei_str_maxf(ptr)
   str_maxf *ptr;
{
   ptr->next_x = str_maxf_freil;
   str_maxf_freil = ptr;
}


frei_r_bereich(ptr)
   r_bereich_elem *ptr;
{
   ptr->next_x = r_bereich_freil;
   r_bereich_freil = ptr;
}


frei_mf(ptr)
   mf_elem *ptr;
{
   ptr->next_x = mf_freil;
   mf_freil = ptr;
}


frei_mischf(ptr)
   mischf_elem *ptr;
{
   ptr->next_x = mischf_freil;
   mischf_freil = ptr;
}



frei_list_of_str_maxf(anf, ende)
   str_maxf *anf;
   str_maxf *ende;
{
   ende->next_x = str_maxf_freil;
   str_maxf_freil = anf;
}


frei_r_bereich_liste(anf, ende)
   r_bereich_elem *anf;
   r_bereich_elem *ende;
{
   ende->next_x = r_bereich_freil;
   r_bereich_freil = anf;
}


frei_mf_liste(anf, ende)
   mf_elem *anf;
   mf_elem *ende;
{
   ende->next_x = mf_freil;
   mf_freil = anf;
}


frei_mischf_liste(anf, ende)
   mischf_elem *anf;
   mischf_elem *ende;
{
   ende->next_x = mischf_freil;
   mischf_freil = anf;
}


rek_frei_r_bereich_liste(anf, ende)
   r_bereich_elem *anf;
   r_bereich_elem *ende;
{
   r_bereich_elem *h1;
   mf_elem *h2;
   mf_elem *h3;

   if (anf != NULL)
   {
      h1 = anf;
      do
      {

         h2 = h1->l_passende;
         if (h2 != NULL)
         {
            while (h2 != NULL)
            {
               if (h2->passende != NULL)
                  frei_mischf_liste(h2->passende, h2->passende->prev);
               h3 = h2;
               h2 = h2->next_x;
            }
            frei_mf_liste(h1->l_passende, h3);
         }

         h2 = h1->r_passende;
         if (h2 != NULL)
         {
            while (h2 != NULL)
            {
               if (h2->passende != NULL)
                  frei_mischf_liste(h2->passende, h2->passende->prev);
               h3 = h2;
               h2 = h2->next_x;
            }
            frei_mf_liste(h1->r_passende, h3);
         }

         h1 = h1->next_x;
      } while (h1 != anf);
      frei_r_bereich_liste(anf, ende);
   }
}


frei_t_reg(ptr)
   t_reg *ptr;
{
   ptr->next_x = t_reg_freil;
   t_reg_freil = ptr;
}


frei_t_reg_liste(ptr)
   t_reg **ptr;
{
   t_reg *ptr1;

   while (*ptr != NULL)
   {
      ptr1 = *ptr;
      *ptr = (*ptr)->next_x;
      frei_t_reg(ptr1);
   }
   *ptr = NULL;
}


frei_t_mf_block(ptr)
   t_mf_block *ptr;
{
   ptr->next_x = t_mf_block_freil;
   t_mf_block_freil = ptr;
}


frei_alle_t_mf_block(block)
   t_mf_block *block;
{
   t_mf_block *h_block;
   t_reg *h_reg1;
   t_reg *h_reg2;

   while (block != NULL)
   {
      h_reg1 = block->first_reg;
      while (h_reg1 != NULL)
      {
         h_reg2 = h_reg1;
         h_reg1 = h_reg1->next_x;
         frei_t_reg(h_reg2);
      }
      h_block = block;
      block = block->next_x;
      frei_t_mf_block(h_block);
   }
}


frei_t_sub_hypo(ptr)
   t_sub_hypo *ptr;
{
   ptr->next_x = t_sub_hypo_freil;
   t_sub_hypo_freil = ptr;
}


frei_alle_sub_hypos(ptr)
   t_sub_hypo *ptr;
{
   t_sub_hypo *h;

   while (ptr != NULL)
   {
      h = ptr->next_x;
      frei_t_sub_hypo(ptr);
      ptr = h;
   }
}




frei_t_hypothesis(ptr)
   t_hypothesis *ptr;
{
   ptr->next_x = t_hypothesis_freil;
   t_hypothesis_freil = ptr;
}


frei_alle_hypothesis(ptr)
   t_hypothesis *ptr;
{
   t_hypothesis *h;

   while (ptr != NULL)
   {
      h = ptr->next_x;
      frei_t_hypothesis(ptr);
      ptr = h;
   }
}












neu(r_ptr)
   regelmenge **r_ptr;
{
   if (freiliste == NULL)
      *r_ptr = (regelmenge *)malloc(sizeof(regelmenge));
   else
   {
      *r_ptr = freiliste;
      freiliste = freiliste->next_x;
   }
   (*r_ptr)->r.l_maxf = NULL;
   (*r_ptr)->r.r_maxf = NULL;
}


neu_str_maxf(ptr)
   str_maxf **ptr;
{
   if (str_maxf_freil == NULL)
      *ptr = (str_maxf *)malloc(sizeof(str_maxf));
   else
   {
      *ptr = str_maxf_freil;
      str_maxf_freil = str_maxf_freil->next_x;
   }

}


neu_r_bereich(ptr)
   r_bereich_elem **ptr;
{
   if (r_bereich_freil == NULL)
      *ptr = (r_bereich_elem *)malloc(sizeof(r_bereich_elem));
   else
   {
      *ptr = r_bereich_freil;
      r_bereich_freil = r_bereich_freil->next_x;
   }
}


neu_mf(ptr)
   mf_elem **ptr;
{
   if (mf_freil == NULL)
      *ptr = (mf_elem *)malloc(sizeof(mf_elem));
   else
   {
      *ptr = mf_freil;
      mf_freil = mf_freil->next_x;
   }
}


neu_mischf(ptr)
   mischf_elem **ptr;
{
   if (mischf_freil == NULL)
      *ptr = (mischf_elem *)malloc(sizeof(mischf_elem));
   else
   {
      *ptr = mischf_freil;
      mischf_freil = mischf_freil->next_x;
   }
}



neu_t_reg(ptr)
   t_reg **ptr;
{
   if (t_reg_freil == NULL)
   {
      *ptr = (t_reg *)malloc(sizeof(t_reg));
      (*ptr)->marke = false;
      (*ptr)->next_x = NULL;
   }
   else
   {
      *ptr = t_reg_freil;
      t_reg_freil = t_reg_freil->next_x;
      (*ptr)->marke = false;
      (*ptr)->next_x = NULL;
   }
}




neu_t_mf_block(ptr)
   t_mf_block **ptr;
{
   if (t_mf_block_freil == NULL)
   {
      *ptr = (t_mf_block *)malloc(sizeof(t_mf_block));
      (*ptr)->first_reg = NULL;
      (*ptr)->next_x = NULL;
   }
   else
   {
      *ptr = t_mf_block_freil;
      t_mf_block_freil = t_mf_block_freil->next_x;
      (*ptr)->act_reg_nr = 0;
      (*ptr)->first_reg = NULL;
      (*ptr)->next_x = NULL;
   }
}




neu_t_sub_hypo(ptr)
   t_sub_hypo **ptr;
{
   if (t_sub_hypo_freil == NULL)
   {
      *ptr = (t_sub_hypo *)malloc(sizeof(t_sub_hypo));
      (*ptr)->next_x = NULL;
   }
   else
   {
      *ptr = t_sub_hypo_freil;
      t_sub_hypo_freil = t_sub_hypo_freil->next_x;
      (*ptr)->next_x = NULL;
   }
}


neu_t_hypothesis(ptr)
   t_hypothesis **ptr;
{
   if (t_hypothesis_freil == NULL)
   {
      *ptr = (t_hypothesis *)malloc(sizeof(t_hypothesis));
      (*ptr)->next_x = NULL;
   }
   else
   {
      *ptr = t_hypothesis_freil;
      t_hypothesis_freil = t_hypothesis_freil->next_x;
      (*ptr)->next_x = NULL;
   }
   (*ptr)->gueltig = false;
   (*ptr)->anz_hypos = 0;
   (*ptr)->args = NULL;
   (*ptr)->ergs = NULL;
   (*ptr)->anz_args = 0;
   (*ptr)->anz_ergs = 0;
   (*ptr)->hypos = NULL;
}







/* End. */
