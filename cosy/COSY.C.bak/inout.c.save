/* Output from p2c, the Pascal-to-C translator */
/* From input file "inout.pas" */


/*
[INHERIT ('DEKL.PEN','ORDERINGS.PEN','SERVICE.PEN','HELP.PEN'), ENVIRONMENT ('IN
OUT.PEN')]
*/


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "orderings.inc"
#include "service.inc"
#include "help.inc"
#include "zkette.inc"
#include "criteria.inc"
#include "speicher.inc"
#include "oberfl.inc"






#define DISPLAY_UNIT    1

#define AUTO_CLOSE      true

#define MAX_WINDOWS     1
#define MAX_FRAME_SIZE  32767
#define WINDOW_COUNT    1

#define EXTRA_FONT      "f9x15"

#define EXTRA_FONT_LEN  5







FILE *protocol;
FILE *temp_protocol;
FILE *statistic;
FILE *temp_statistic;
FILE *infile;
FILE *outfile;

boolean temp_stat_open;
boolean temp_prot_open;

f_n_type f_name;
f_n_type protocol_file;
f_n_type statistic_file;
f_n_type temp_protocol_file;
f_n_type temp_statistic_file;

statistic_params kbs_statistic;
statistic_params kbm_statistic;

char strategie;
char alpha;
char reduce_strategy;
char ord_type;
char lex_ord_dir;
field precedence_string;
integer prec_str_length;
table syllable_table;
rl_status_typ rl_status;
char choose_priority;
char norm_strategy;
char take_rules;
char pair_strategy;
char pair_criteria;
char last_crit;
char incomp_pairs;
char tietze_handling;
boolean no_ip_handling;
boolean pc_po_marked;
char hypothesis_gen;

integer new_rules;
integer maximum;
integer max_pairs;
integer pp_intervall;

integer number_pairs;
integer number_rules;
integer number_elim_pairs;
integer length_greater1;
integer length_greater2;
integer failed;
integer nfound;

integer mod_rules;
integer min_lg1;
integer min_lg2;
integer min_failed;
integer min_found;

integer plus_steps;
integer normal_steps;
integer min_plus_steps;
integer min_normal_steps;

integer plus_overlap;
boolean overlap_statistic;
boolean minimize_statistic;
boolean norm_listing;
boolean pair_listing;
boolean minimize_rules;
boolean sort_rules;
boolean interrupt;
integer inter_steps;
boolean protocol_steps;
boolean diagramm;
boolean choose_norms;
boolean reduce_test;
boolean made_test;
boolean made_run;
boolean all_norms;
boolean terminal;
boolean delete_x_x;
boolean interrupted;
boolean insert_x_x;
boolean rule_history;

boolean extended_x;
boolean ord_changed;
boolean status_changed;

regelmenge *add_rules;
regelmenge *completed_system[4];
regelmenge *generated_system;
regelmenge *rules_to_reduce;
regelmenge *reduced_rules;
regelmenge *rules_new;

regelmenge *all_rules;
regelmenge *all_rules_last;
regelmenge *all_rules_generated;
integer abs_rule_nr;
integer abs_rule_nr_interr;

regelmenge *postponing_set;
regelmenge *last_pp_element;

undo_record *undo_list;

regelmenge *dummy;
char i;
boolean weights_defined;
boolean ro_defined;
boolean varied;
boolean first;
boolean illegal_letters;
boolean rules_changed;
boolean once_changed;
boolean prec_total;
boolean echo_mode;

integer all_time;
integer all_norm_time;
integer all_min_time;
integer all_elim_time;

integer errstatus;
integer times_diagramm;

integer quit_count = 0;
boolean quit_pressed = false;
integer is_remember;
boolean ir_remember;

integer haeufigkeit = 3;


/* vorlaeufig fuer criteria */



extern make_rules();

/*von knuthbend.pas*/

extern normalize();


/*von knuthbend.pas*/




/************************ prozedurdefinitionen ********************************************/






int card(alphabet_)
   type_of_sigma alphabet_;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : alphabet                                             **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : CARD liefert die Maechtigkeit einer Menge           **/
   /** -----------   vom Typ type_of_sigma.                              **/
   /**                                                                   **/
   /***********************************************************************/
   type_of_sigma alphabet;
   integer i;
   integer j;

   P_setcpy(alphabet, alphabet_);
   j = 0;
   for (i = F_CHAR; i <= L_CHAR; i++)
   {
      if (P_inset(i, alphabet))
         j++;
   }
   return (j);
}


char *int2tostring(result, i)
   char result[256];
   int i;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : i                                                    **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : Int2ToString wandelt eine zweistellige positive     **/
   /** -----------   Integer-Zahl in einen entsprechenden String um.     **/
   /**                                                                   **/
   /***********************************************************************/
   *result = i / 10 + '0';
   result[1] = i % 10 + '0';
   return (result);
}  /*Int2ToString*/





 inttostring(result, i, len)
   kurz_zkette result;
   int i;
   int len;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : i,len                                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : IntToString wandelt eine positive Integer-Zahl in   **/
   /** -----------   einen entsprechenden String vom Typ kurz_zkette um. **/
   /**               Das Ergebnis ist rechtsbuendig und hat eine Laenge  **/
   /**               von len Zeichen, evt. mit blanks aufgefuellt.       **/
   /**                                                                   **/
   /***********************************************************************/
   integer j;
   integer d;
   integer l;

   memcpy(result,
     "                                                                                                                                                                                                                                                                ",
     sizeof(kurz_zkette));
   d = 1;
   l = 0;
   while (i / d > 0)
   {
      d *= 10;
      l++;
   }
   d /= 10;
   if (len > l)
      j = len - l + 1;
   else
      j = 1;
   while (d > 0)
   {
      result[j - 1] = i / d + '0';
      i %= d;
      d /= 10;
      j++;
   }
}  /*IntToString*/






int zaehle_regeln(rules)
   regelmenge *rules;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : rules                                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : Diese F. liefert die Anzahl der Regeln von rules    **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   integer i;

   i = 0;
   while (rules != NULL)
   {
      i++;
      rules = rules->next_x;
   }
   return (i);

}  /*zaehle_regeln*/




print_diagramm(outfile, anz, art)
   FILE *outfile;
   int anz;
   int art;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : outfile                                              **/
   /**                                                                   **/
   /**      -val. : anz                                                  **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : Diese P. druckt eine Zeile, bestehend aus anz       **/
   /** -----------   blanks und einem Stern auf outfile, falls anz <= 85.**/
   /**               Ansonsten wird anz nach outfile geschrieben.        **/
   /**               art=1 : output art=2 : sonstige Datei               **/
   /**                                                                   **/
   /***********************************************************************/
   kurz_zkette zk;
   integer maxi;

   maxi = 85;
   if (art == 1)
   {
      if (times_diagramm % 40 == 0 && anz <= maxi)
      {
         times_diagramm = 1;
         fprintf(outfile,
           "\n----------------------------------- number of rules ----------------------------------\n");
         fprintf(outfile,
           "     |    |    |    |    |    |    |    |    |    |    |    |    |    |    |    |    |\n");
         fprintf(outfile,
           "     5    10   15   20   25   30   35   40   45   50   55   60   65   70   75   80   85\n\n");
      }
      else
         times_diagramm++;
   }
   else if (times_diagramm == 0)
   {
      fprintf(outfile,
        "\n----------------------------------- number of rules ----------------------------------\n");
      fprintf(outfile,
        "     |    |    |    |    |    |    |    |    |    |    |    |    |    |    |    |    |\n");
      fprintf(outfile,
        "     5    10   15   20   25   30   35   40   45   50   55   60   65   70   75   80   85\n\n");
   }
   memcpy(zk,
     "                                                                                                                                                                                                                                                                ",
     sizeof(kurz_zkette));
   if (anz > maxi)
      fprintf(outfile, "  %12d\n", anz);
   else
   {
      fprintf(outfile, "%.*s", anz, zk);
      fprintf(outfile, "*\n");
   }
}  /*PRINT_DIAGRAMM*/


/*************************************************************************************************/












copy_file(glob_file, temp_file)
   FILE *glob_file;
   FILE *temp_file;
{
   char zeile[MAXLENG * 2 + 50];
   int  i;

   rewind(temp_file);
   while (!P_eof(temp_file))
   {
      P_readlnpaoc(temp_file, zeile, MAXLENG * 2 + 50);
      for ( i=strlen(zeile)-2; (i>0)&&(zeile[i]==' '); --i )
         /* nix */;
      zeile[i+1] = '\0';
      fprintf(glob_file, "%-1s\n", zeile);
   }
}



















plus_minus_terminal(flag, pos)
   boolean flag;
   int pos;
{
   if (flag)
      schreibe("+", pos, 1 );
   else
      schreibe("-", pos, 1 );
}



print_status_terminal()
{
   kurz_zkette temp;


   switch (strategie)
   {

    case 1:
      schreibe( "kbs", 2, 3);
      break;

    case 2:
      schreibe( "kbm", 2, 3 );
      break;

    case 3:
      schreibe( "kba", 2, 3 );
      break;
   }


   inttostring(temp, ord_type, 1);
   schreibe(temp, 6, 1);

   plus_minus_terminal(sort_rules, 9);

   plus_minus_terminal(minimize_rules, 12);

   switch (norm_strategy)
   {

    case 1:
      schreibe( "aa", 15, 2 );
      break;

    case 2:
      schreibe( "oa", 15, 2 );
      break;

    case 3:
      schreibe( "oo", 15, 2 );
      break;

    case 4:
      schreibe( "al", 15, 2 );
      break;
   }

   plus_minus_terminal(choose_norms, 18);

   switch (choose_priority)
   {

    case 1:
      schreibe( "sf", 21, 2 );
      break;

    case 2:
      schreibe( "lf", 21, 2 );
      break;
   }

   switch (take_rules)
   {

    case 1:
      schreibe( "al", 24, 2 );
      break;

    case 2:
      schreibe( "no", 24, 2 );
      break;

    case 3:
      schreibe( "on", 24, 2 );
      break;
   }

   switch (reduce_strategy)
   {

    case 1:
      schreibe( "bf", 27, 2 );
      break;

    case 2:
      schreibe( "sr", 27, 2 );
      break;

    case 3:
      schreibe( "sm", 27, 2 );
      break;

    case 5:
      schreibe( "ss", 27, 2 );
      break;

    case 6:
      schreibe( "lm", 27, 2 );
      break;

    case 7:
      schreibe( "pa", 27, 2 );
      break;

    case 8:
      schreibe( "al", 27, 2 );
      break;
   }

   plus_minus_terminal(reduce_test, 30);

   switch (pair_strategy)
   {

    case 1:
      schreibe( "fc", 33, 2 );
      break;

    case 2:
      schreibe( "so", 33, 2 );
      break;
   }

   switch (pair_criteria)
   {

    case 1:
      schreibe( "no", 36, 2 );
      break;

    case 2:
      schreibe( "ka", 36, 2 );
      break;

    case 3:
      schreibe( "wi", 36, 2 );
      break;

    case 4:
      schreibe( "ku", 36, 2 );
      break;

    case 5:
      schreibe( "op", 36, 2 );
      break;

    case 6:
      schreibe( "po", 36, 2 );
      break;

    case 7:
      schreibe( "al", 36, 2 );
      break;
   }

   switch (incomp_pairs)
   {

    case 1:
      schreibe( "pe", 39, 2 );
      break;

    case 2:
      schreibe( "st", 39, 2 );
      break;

    case 3:
      schreibe( "pp", 39, 2 );
      break;

    case 4:
      schreibe( "us", 39, 2 );
      break;
   }

   switch (tietze_handling)
   {

    case 1:
      schreibe( "au", 42, 2 );
      break;

    case 2:
      schreibe( "us", 42, 2 );
      break;
   }

   plus_minus_terminal(overlap_statistic, 45);

   plus_minus_terminal(minimize_statistic, 48);

   plus_minus_terminal(norm_listing, 51);

   plus_minus_terminal(pair_listing, 54);

   plus_minus_terminal(protocol_steps, 57);

   plus_minus_terminal(interrupt, 60);


   inttostring(temp, inter_steps, 5);
   schreibe(temp, 64, 5);

   inttostring(temp, maximum, 6);
   schreibe(temp, 71, 6);

   inttostring(temp, max_pairs, 6);
   schreibe(temp, 79, 6);

}



plus_minus(outfile, flag)
   FILE *outfile;
   boolean flag;
{
   if (flag)
      fprintf(outfile, " + ");
   else
      fprintf(outfile, " - ");
}


print_status(outfile)
   FILE *outfile;
{
   fprintf(outfile,
     "       ------------------------------------STATUS:------------------------------------------\n");
   fprintf(outfile,
     "       | CS  WO SR MR NS CN CP TR RS RT PS PC IP TH OS MS NL PL PR IN   IS    MN     MP    |\n");

   switch (strategie)
   {

    case 1:
      fprintf(outfile, "       | kbs ");
      break;

    case 2:
      fprintf(outfile, "       | kbm ");
      break;

    case 3:
      fprintf(outfile, "       | kba ");
      break;
   }

   fprintf(outfile, " %d ", ord_type);

   plus_minus(outfile, sort_rules);

   plus_minus(outfile, minimize_rules);

   switch (norm_strategy)
   {

    case 1:
      fprintf(outfile, "aa ");
      break;

    case 2:
      fprintf(outfile, "oa ");
      break;

    case 3:
      fprintf(outfile, "oo ");
      break;

    case 4:
      fprintf(outfile, "al ");
      break;
   }

   plus_minus(outfile, choose_norms);

   switch (choose_priority)
   {

    case 1:
      fprintf(outfile, "sf ");
      break;

    case 2:
      fprintf(outfile, "lf ");
      break;
   }

   switch (take_rules)
   {

    case 1:
      fprintf(outfile, "al ");
      break;

    case 2:
      fprintf(outfile, "no ");
      break;

    case 3:
      fprintf(outfile, "on ");
      break;
   }

   switch (reduce_strategy)
   {

    case 1:
      fprintf(outfile, "bf ");
      break;

    case 2:
      fprintf(outfile, "sr ");
      break;

    case 3:
      fprintf(outfile, "sm ");
      break;

    case 5:
      fprintf(outfile, "ss ");
      break;

    case 6:
      fprintf(outfile, "lm ");
      break;

    case 7:
      fprintf(outfile, "pa ");
      break;

    case 8:
      fprintf(outfile, "al ");
      break;
   }

   plus_minus(outfile, reduce_test);

   switch (pair_strategy)
   {

    case 1:
      fprintf(outfile, "fc ");
      break;

    case 2:
      fprintf(outfile, "so ");
      break;
   }

   switch (pair_criteria)
   {

    case 1:
      fprintf(outfile, "no ");
      break;

    case 2:
      fprintf(outfile, "ka ");
      break;

    case 3:
      fprintf(outfile, "wi ");
      break;

    case 4:
      fprintf(outfile, "ku ");
      break;

    case 5:
      fprintf(outfile, "op ");
      break;

    case 6:
      fprintf(outfile, "po ");
      break;

    case 7:
      fprintf(outfile, "al ");
      break;
   }

   switch (incomp_pairs)
   {

    case 1:
      fprintf(outfile, "pe ");
      break;

    case 2:
      fprintf(outfile, "st ");
      break;

    case 3:
      fprintf(outfile, "pp ");
      break;

    case 4:
      fprintf(outfile, "us ");
      break;
   }

   switch (tietze_handling)
   {

    case 1:
      fprintf(outfile, "au ");
      break;

    case 2:
      fprintf(outfile, "us ");
      break;
   }


   plus_minus(outfile, overlap_statistic);

   plus_minus(outfile, minimize_statistic);

   plus_minus(outfile, norm_listing);

   plus_minus(outfile, pair_listing);

   plus_minus(outfile, protocol_steps);

   plus_minus(outfile, interrupt);

   fprintf(outfile, " %5d ", inter_steps);

   fprintf(outfile, "%6d ", maximum);

   fprintf(outfile, "%6d |\n", max_pairs);

   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n\n");
}


enter(proc_name_, timer)
   char proc_name_[256];
   int *timer;
{  /**ENTER**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB,             **/
   /**                                         STRATEGIE_MOD             **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : timer     | Zeitmessvariable                         **/
   /**                                                                   **/
   /**      -val. : proc_name | String                                   **/
   /**                                                                   **/
   /**     -glob. : output                                               **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : ENTER gibt Startmeldung fuer 'proc_name' und        **/
   /** -----------   initialisiert 'timer'.                              **/
   /**                                                                   **/
   /***********************************************************************/
   char proc_name[256];

   strcpy(proc_name, proc_name_);
   if (protocol_steps)
   {
      printf("\n       *** Entering : %s\n", proc_name);
      *timer = clock_x();
   }
}  /**ENTER**/


leave(proc_name_, time_used)
   char proc_name_[256];
   int time_used;
{  /**LEAVE**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB,             **/
   /**                                         STRATEGIE_MOD             **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : proc_name    | String                                **/
   /**              time_used    | Zeitmessvariable                      **/
   /**                                                                   **/
   /** description : LEAVE gibt Schlussmeldung fuer 'proc_name' und ver- **/
   /** -----------   brauchte Zeit seit dem letzten ENTER fuer           **/
   /**               'time_used'.                                        **/
   /**                                                                   **/
   /***********************************************************************/
   char proc_name[256];
   float time_sec;

   strcpy(proc_name, proc_name_);
   if (protocol_steps)
   {
      printf("       *** Leaving : %s\n", proc_name);
      time_sec = time_used / 1000.0;
      printf("       *** CPU_time elapsed : %8.3f sec.\n", time_sec);
      fprintf(temp_protocol,
              "\n       *** CPU_time elapsed in %s: %10.3f sec.\n\n",
              proc_name, time_sec);
   }
}  /**LEAVE**/











print_strat(outfile)
   FILE *outfile;
{  /**PRINT_STRAT**/
   fprintf(outfile, "\n\n");
   if (strategie == 2)
   {
      fprintf(outfile,
        "       +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
      fprintf(outfile,
        "       ++++++++++++++++++++++++++++ KNUTH_BENDIX_MODIFIED ++++++++++++++++++++++++++++++++++\n");
      fprintf(outfile,
        "       +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
   }
   else
   {
      fprintf(outfile,
        "       =====================================================================================\n");
      fprintf(outfile,
        "       ============================ KNUTH_BENDIX_STANDARD ==================================\n");
      fprintf(outfile,
        "       =====================================================================================\n");
   }
}  /**PRINT_STRAT**/


print_fail(outfile)
   FILE *outfile;
{  /**PRINT_FAIL**/
   fprintf(outfile,
           "\n\n               ------------------------------\n");
   fprintf(outfile, "               ---------- FAILURE -----------\n");
   fprintf(outfile,
           "               ------------------------------\n\n\n");
}  /**PRINT_FAIL**/


print_hit(outfile)
   FILE *outfile;
{  /**PRINT_HIT**/
   fprintf(outfile,
           "\n\n\n\n               ++++++++++++++++++++++++++++++\n");
   fprintf(outfile, "               ++++++++++++ HIT +++++++++++++\n");
   fprintf(outfile,
           "               ++++++++++++++++++++++++++++++\n\n\n");
}  /**PRINT_HIT**/




print_end(outfile)
   FILE *outfile;
{
   fprintf(outfile, "\n\n");
   if (strategie == 2)
   {
      fprintf(outfile,
        "       +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
      fprintf(outfile,
        "       +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
      fprintf(outfile,
        "       +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
   }
   else
   {
      fprintf(outfile,
        "       -------------------------------------------------------------------------------------\n");
      fprintf(outfile,
        "       -------------------------------------------------------------------------------------\n");
      fprintf(outfile,
        "       -------------------------------------------------------------------------------------\n");
   }
   fprintf(outfile, "\n\n");
}







print_status_changed(outfile)
   FILE *outfile;
{  /**PRINT_STATUS_CHANGED**/
   fprintf(outfile, "\n\n\n");
   fprintf(outfile, "               !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
   fprintf(outfile, "               !!!!!!! STATUS CHANGED !!!!!!!\n");
   fprintf(outfile,
           "               !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n\n\n\n");
}  /**PRINT_STATUS_CHANGED**/











print_deleted(outfile)
   FILE *outfile;
{  /**PRINT_DELETED**/
   fprintf(outfile,
           "\n\n\n               !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
   fprintf(outfile, "               !!!!!!!!!! DELETED !!!!!!!!!!!\n");
   fprintf(outfile, "               !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
}  /**PRINT_DELETED**/


print_rules_added(outfile)
   FILE *outfile;
{  /**PRINT_RULES_ADDED**/
   fprintf(outfile, "\n\n");
   fprintf(outfile, "               !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
   fprintf(outfile, "               !!!!!!!!!! NEW RULES !!!!!!!!!\n");
   fprintf(outfile, "               !!!!!!!!!!   ADDED   !!!!!!!!!\n");
   fprintf(outfile, "               !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
}  /**PRINT_RULES_ADDED**/


print_stop(outfile, letter)
   FILE *outfile;
   char letter;
{  /**PRINT_STOP**/
   fprintf(outfile,
     "\n       !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! STOPPED !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
   if (letter == 'u')
      fprintf(outfile,
        "       !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! by the user !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
   else if (letter == 'r')
      fprintf(outfile,
        "       !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! too many rules !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
   else if (letter == 'i')
      fprintf(outfile,
        "       !!!!!!!!!!!!!!!!!!!!!!!!!!!!!! incomparible pairs !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
   else
      fprintf(outfile,
        "       !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! too many pairs !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
   fprintf(outfile, "\n");
}  /**PRINT_STOP**/


print_pairs_number(outfile, count)
   FILE *outfile;
   int count;
{
   fprintf(outfile,
     "\n\n       ////////%4d critical_pairs generated ////////\n\n\n",
     count);
}




print_rules(outfile, rule, message_, connect, hist)
   FILE *outfile;
   regelmenge *rule;
   char message_[256];
   char connect;
   boolean hist;
{  /**PRINT_RULES**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB,             **/
   /**                                         STRATEGIE_MOD             **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : outfile   | Ausgabedatei                             **/
   /**                                                                   **/
   /**      -val. : rule      | Listenkopf                               **/
   /**              message   | Ueberschrift                             **/
   /**              connect   | Indikator Regeln/Paare                   **/
   /**                                                                   **/
   /** description : PRINT schreibt die .r-Komponente der Elemente aus   **/
   /** -----------   'rule' als Regeln oder Paare in die Datei 'outfile'.**/
   /**                                                                   **/
   /***********************************************************************/
   char message[256];
   integer index;
   integer sp;
   wort left;
   wort right;
   regelmenge *with;

   strcpy(message, message_);
   fprintf(outfile,
     "\n       **********************************************\n");
   fprintf(outfile, "       %s\n", message);
   fprintf(outfile,
           "       **********************************************\n");
   index = 1;
   while (rule != NULL)
   {
      with = rule;

      if (with->r.links.length == 0)
      {
         memcpy(left.str,
           "<eps>                                                                                                                                                                                                                                                          ",
           sizeof(zkette));
         left.length = 5;
      }
      else
         left = with->r.links;
      if (with->r.rechts.length == 0)
      {
         memcpy(right.str,
           "<eps>                                                                                                                                                                                                                                                          ",
           sizeof(zkette));
         right.length = 5;
      }
      else
         right = with->r.rechts;

      if (hist)
         fprintf(outfile, "%7c*r%3d*%3c", ' ', with->nr, ' ');
      else
         fprintf(outfile, "%10c", ' ');

      if (pair_criteria == 6)
      {
         if (with->pc_po_mark)
            fprintf(outfile, "        1  ");
         else
            fprintf(outfile, "        0  ");
         fprintf(outfile, "   %4d:  %.*s",
                 index, left.length, left.str);
      }
      else
         fprintf(outfile, "%4d:  %.*s", index, left.length, left.str);

      switch (connect)
      {

       case '>':
         fprintf(outfile, " --> ");
         break;

       case ':':
         fprintf(outfile, "  :  ");
         break;
      }
      fprintf(outfile, "%.*s", right.length, right.str);

      /*
             sp:=left.length+5+right.length;
             if sp>35 then sp:=4
                      else sp:=35+4-sp;
      */
      sp = 6;

      if (hist)
      {
         if (rule->eltern.el1 > 0)
            fprintf(outfile, "%*c[r%x\r%x]\n",
                    sp, ' ', rule->eltern.el1, rule->eltern.el2);
         else
         {
            switch (rule->eltern.el1)
            {

             case -1:
               fprintf(outfile, "%*c[initial]\n", sp, ' ');
               break;

             case -2:
               fprintf(outfile, "%*c[added]\n", sp, ' ');
               break;

             case -3:  /*Interreduziert*/
               fprintf(outfile, "%*c[red. r%x]\n",
                       sp, ' ', rule->eltern.el2);
               break;

             case -4:  /*Tietze Transf.*/
               fprintf(outfile, "%*c[added]\n", sp, ' ');
               break;

             default:
               fprintf(outfile, "%*c[?\?]\n", sp, ' ');
               break;
            }/*case*/
         }
      }
      else
         fprintf(outfile, "\n");
      rule = with->next_x;
      index++;
   }
   fprintf(outfile,
     "       **********************************************\n\n");
}  /**PRINT_RULES**/








print_all_pairs(outfile, pairs)
   FILE *outfile;
   regelmenge *pairs;
{  /**PRINT_RULES**/


   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB,             **/
   /**                                         STRATEGIE_MOD             **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : outfile   | Ausgabedatei                             **/
   /**                                                                   **/
   /**      -val. : rule      | Listenkopf                               **/
   /**              message   | Ueberschrift                             **/
   /**              connect   | Indikator Regeln/Paare                   **/
   /**                                                                   **/
   /** description : PRINT schreibt die .r-Komponente der Elemente aus   **/
   /** -----------   'rule' als Regeln oder Paare in die Datei 'outfile'.**/
   /**                                                                   **/
   /***********************************************************************/
   integer index;
   wort left;
   wort right;
   regelmenge *with;

   fprintf(outfile,
     "\n       //////////////////////////////////////////////\n");
   fprintf(outfile,
           "                     CRITICAL_PAIRS                  \n");
   fprintf(outfile,
           "       //////////////////////////////////////////////\n");
   index = 1;
   while (pairs != NULL)
   {
      with = pairs;
      fprintf(outfile, "         (%3d,%3d)",
              with->nr / 10000, with->nr % 10000);
      if (with->r.links.length == 0)
      {
         memcpy(left.str,
           "<eps>                                                                                                                                                                                                                                                          ",
           sizeof(zkette));
         left.length = 5;
      }
      else
         left = with->r.links;
      if (with->r.rechts.length == 0)
      {
         memcpy(right.str,
           "<eps>                                                                                                                                                                                                                                                          ",
           sizeof(zkette));
         right.length = 5;
      }
      else
         right = with->r.rechts;
      fprintf(outfile, "       %4d:  %.*s",
              index, left.length, left.str);
      fprintf(outfile, "  :  %.*s\n", right.length, right.str);
      pairs = with->next_x;
      index++;
   }
   fprintf(outfile,
     "       //////////////////////////////////////////////\n\n");
}  /**PRINT_RULES**/











print_all_pairs_sorted(outfile, pairs)
   FILE *outfile;
   list_of_crit_words *pairs;
{  /**PRINT_ALL_PAIRS_SORTED**/
   list_of_crit_words *ptr;

   if (pairs == NULL)
   {
      fprintf(outfile,
        "\n       //////////////////////////////////////////////\n");
      fprintf(outfile,
        "                     CRITICAL_PAIRS                  \n");
      fprintf(outfile,
        "       //////////////////////////////////////////////\n\n");
   }
   else
   {
      fprintf(outfile,
        "\n       //////////////////////////////////////////////\n");
      fprintf(outfile,
        "                     CRITICAL_PAIRS                  \n");
      fprintf(outfile,
        "       //////////////////////////////////////////////\n");

      ptr = pairs;
      while (ptr != NULL)
      {
         fprintf(outfile, "       overlap        :  %.*s\n",
                 ptr->crit_word.length, ptr->crit_word.str);

         fprintf(outfile, "       rule1          :  %.*s  -->  ",
                 ptr->rule_left->r.links.length,
                 ptr->rule_left->r.links.str);
         if (ptr->rule_left->r.rechts.length == 0)
            fprintf(outfile, "<eps>\n");
         else
            fprintf(outfile, "%.*s\n",
                    ptr->rule_left->r.rechts.length,
                    ptr->rule_left->r.rechts.str);

         fprintf(outfile, "       rule2          :  %.*s  -->  ",
                 ptr->rule_right->r.links.length,
                 ptr->rule_right->r.links.str);
         if (ptr->rule_right->r.rechts.length == 0)
            fprintf(outfile, "<eps>\n");
         else
            fprintf(outfile, "%.*s\n",
                    ptr->rule_right->r.rechts.length,
                    ptr->rule_right->r.rechts.str);

         fprintf(outfile, "       crit_word1     :  %.*s\n",
                 ptr->crit_pair1.length, ptr->crit_pair1.str);
         fprintf(outfile, "       crit_word2     :  %.*s\n",
                 ptr->crit_pair2.length, ptr->crit_pair2.str);
         fprintf(outfile,
           "       //////////////////////////////////////////////\n\n");
         ptr = ptr->succ;
      }
   }
}



print_wrong_rule()
{
   printf("\n\007--->>  This rule does not exist         !!!\n");
   printf("--->>  Look for the rules by:  sh:rules !!!\n\n");
}





print_rl_status(outfile, alphabet_, rl_status_)
   FILE *outfile;
   type_of_sigma alphabet_;
   rl_status_typ rl_status_;
{
   type_of_sigma alphabet;
   rl_status_typ rl_status;
   integer z;
   char c;
   short temp;

   P_setcpy(alphabet, alphabet_);
   memcpy(rl_status, rl_status_, sizeof(rl_status_typ));
   fprintf(outfile, "            Status:\n");
   fprintf(outfile, "            =======\n\n\n");
   fprintf(outfile,
     "                 A| Status(A)         A| Status(A)         A| Status(A)\n");
   fprintf(outfile,
     "            ------|----------      ----|----------      ----|----------\n");
   z = 0;
   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      c = temp;
      if (P_inset(c, alphabet))
      {
         if (z == 2)
         {
            fprintf(outfile, "          %c|    %c    \n",
                    c, rl_status[c - F_CHAR]);
            z = 0;
         }
         else if (z == 1)
         {
            fprintf(outfile, "          %c|    %c    ",
                    c, rl_status[c - F_CHAR]);
            z++;
         }
         else
         {
            fprintf(outfile, "                 %c|    %c    ",
                    c, rl_status[c - F_CHAR]);
            z++;
         }
      }
   }
   fprintf(outfile, "\n\n");
}






print_weights(outfile, alphabet_, function_g_)
   FILE *outfile;
   type_of_sigma alphabet_;
   g_type function_g_;
{
   type_of_sigma alphabet;
   g_type function_g;
   integer z;
   short temp;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   P_setcpy(alphabet, alphabet_);
   fprintf(outfile, "            Weighting-function G:\n");
   fprintf(outfile, "            =====================\n\n\n");
   fprintf(outfile,
     "                 A|  G(A)          A|  G(A)          A|  G(A)\n");
   fprintf(outfile,
     "            ------|-------      ----|-------      ----|-------\n");
   z = 0;
   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      i = temp;
      if (P_inset(i, alphabet))
      {
         if (z == 2)
         {
            fprintf(outfile, "          %c|%6d\n",
                    i, function_g[i - 1]);
            z = 0;
         }
         else if (z == 1)
         {
            fprintf(outfile, "          %c|%6d", i, function_g[i - 1]);
            z++;
         }
         else
         {
            fprintf(outfile, "                 %c|%6d",
                    i, function_g[i - 1]);
            z++;
         }
      }
   }
   fprintf(outfile, "\n\n");
}






print_ro(outfile, alphabet_, ro_)
   FILE *outfile;
   type_of_sigma alphabet_;
   g_type ro_;
{
   type_of_sigma alphabet;
   g_type ro;
   integer z;
   short temp;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      ro[alpha] = ro_[alpha];

   P_setcpy(alphabet, alphabet_);
   fprintf(outfile, "            RO-Values:\n");
   fprintf(outfile, "            ==========\n\n\n");
   fprintf(outfile,
     "                 A| RO(A)          A| RO(A)          A| RO(A)\n");
   fprintf(outfile,
     "            ------|-------      ----|-------      ----|-------\n");
   z = 0;
   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      i = temp;
      if (P_inset(i, alphabet))
      {
         if (z == 2)
         {
            fprintf(outfile, "          %c|%6d\n", i, ro[i - 1]);
            z = 0;
         }
         else if (z == 1)
         {
            fprintf(outfile, "          %c|%6d", i, ro[i - 1]);
            z++;
         }
         else
         {
            fprintf(outfile, "                 %c|%6d", i, ro[i - 1]);
            z++;
         }
      }
   }
   fprintf(outfile, "\n\n");
}


/* Local variables for print_ordering: */
struct LOC_print_ordering {
   FILE *outfile;
   type_of_sigma alphabet;
   field precedence_string;
   boolean something_printed;
} ;

print_precedence_in(outfile, precedence_string_, LINK)
   FILE *outfile;
   field precedence_string_;
   struct LOC_print_ordering *LINK;
{  /**PRINT_PRECEDENCE**/
   field precedence_string;
   integer i;
   integer j;
   integer k;
   field test_string;
   integer test_string_length;
   int forlim;

   memcpy(precedence_string, precedence_string_, sizeof(field));

   LINK->something_printed = true;
   j = 1;
   test_string_length = 0;
   forlim = prec_str_length;
   for (i = 0; i < forlim; i++)
   {
      if (P_inset(precedence_string[i], LINK->alphabet))
      {
         test_string[j - 1] = precedence_string[i];
         test_string_length++;
         j++;
      }
   }

   i = test_string_length;
   k = 1;
   while (i >= 14)
   {
      fprintf(outfile, "            *                 ");
      for (j = 1; j <= 13; j++)
      {
         fprintf(outfile, "%c.>", test_string[k - 1]);
         k++;
      }
      fprintf(outfile, "%c", test_string[k - 1]);
      if (k + 1 > test_string_length)
         fprintf(outfile, "  *\n");
      else
         fprintf(outfile, ".>*\n");
      k++;
      i -= 14;
   }
   fprintf(outfile, "            *                 ");
   forlim = k + i - 3;
   for (j = k - 1; j <= forlim; j++)
      fprintf(outfile, "%c.>", test_string[j]);
   if (i > 0)
      fprintf(outfile, "%c%*c*\n",
              test_string[k + i - 2], 44 - i * 3, ' ');
   else
      fprintf(outfile,
              "                                          *\n");
}



boolean forts_in(w, c, LINK)
   wort w;
   char c;
   struct LOC_print_ordering *LINK;
{
   boolean result;
   boolean nein;
   char b;
   short temp;

   nein = false;
   if (w.length == 0)
   {
      for (temp = F_CHAR; temp <= L_CHAR; temp++)
      {
         b = temp;
         if (syllable_table[b - F_CHAR][c - F_CHAR] == 1)
         {
            nein = true;
            break;
         }
      }
      if (!nein)
      {
         nein = true;
         for (temp = F_CHAR; temp <= L_CHAR; temp++)
         {
            b = temp;
            if (b != c && syllable_table[b - F_CHAR][c - F_CHAR] == 0)
            {
               nein = false;
               break;
            }
         }
      }
   }
   else
   {  /*w.length>0*/
      if (syllable_table[w.str[w.length - 1] - F_CHAR]
          [c - F_CHAR] != 1)
         nein = true;
      else
      {
         for (temp = F_CHAR; temp <= L_CHAR; temp++)
         {
            b = temp;
            if (syllable_table[w.str[w.length - 1] - F_CHAR]
                [b - F_CHAR] == 1
                && syllable_table[b - F_CHAR][c - F_CHAR] == 1)
            {
               nein = true;
               break;
            }
         }
      }
   }
   return (!nein);
}



w_prec_in(w, s, LINK)
   wort w;
   boolean s;
   struct LOC_print_ordering *LINK;
{
   wort ww;
   char bu;
   short temp;
   char forlim;

   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      bu = temp;
      if (forts_in(w, bu, LINK))
      {
         s = false;
         ww = w;
         ww.length++;
         ww.str[ww.length - 1] = bu;
         w_prec_in(ww, true, LINK);
      }
   }

   if (w.length > 1 && s)
   {
      forlim = w.length;
      for (i = 1; i <= forlim; i++)
         LINK->precedence_string[i - 1] = w.str[i - 1];
      prec_str_length = w.length;
      print_precedence_in(LINK->outfile, LINK->precedence_string, LINK);
   }
}


print_ordering(outfile_, o_type, alphabet_, function_g_,
               precedence_string_)
   FILE *outfile_;
   int o_type;
   type_of_sigma alphabet_;
   g_type function_g_;
   field precedence_string_;
{  /**PRINT_ORDERING**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB,             **/
   /**                                         STRATEGIE_MOD             **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : outfile      | Ausgabedatei                          **/
   /**                                                                   **/
   /**      -val. : o_type       | aktuelle Wohlordnung                  **/
   /**                                                                   **/
   /**     -glob. : function_g   | Funktion fuer Ordnung vom Typ 3       **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : PRINT_ORDERING schreibt eine Beschreibung der aktu- **/
   /** -----------   ellen Ordnung und im Falle 'o_type'=3 die Belegung  **/
   /**               von 'function_g' in die Datei 'outfile'.            **/
   /**                                                                   **/
   /***********************************************************************/
   struct LOC_print_ordering V;
   g_type function_g;
   wort w;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   V.outfile = outfile_;
   P_setcpy(V.alphabet, alphabet_);
   memcpy(V.precedence_string, precedence_string_, sizeof(field));
   V.something_printed = false;
   w.length = 0;
   fprintf(V.outfile,
     "            **** ORDERING : *********************************************\n");
   fprintf(V.outfile,
     "            *                                                           *\n");
   switch (o_type)
   {

    case 1:
      fprintf(V.outfile,
        "            *Typ1: X < Y <==> | X | < | Y | or                          *\n");
      fprintf(V.outfile,
        "            *                 ( | X | = | Y | and X <. Y )              *\n");
      fprintf(V.outfile,
        "            *            with:                                          *\n");
      w_prec_in(w, true, &V);
      break;

    case 2:
      fprintf(V.outfile,
        "            *Typ2: X < Y <==> | X |a < | Y |a or                        *\n");
      fprintf(V.outfile,
        "            *                 ( | X |a = | Y |a and X <. Y );           *\n");
      fprintf(V.outfile,
        "            *                                  SIGMA = {a,b};           *\n");
      fprintf(V.outfile,
        "            *            with:                                          *\n");
      fprintf(V.outfile,
        "            *                 b.>a                                      *\n");
      break;

    case 3:
      fprintf(V.outfile,
        "            *Typ3: Knuth- Bendix- ordering with weighting-function G    *\n");
      fprintf(V.outfile,
        "            *      X < Y <==> G(X) < G(Y) or                            *\n");
      fprintf(V.outfile,
        "            *                 (G(X) = G(Y) and X <. Y)                  *\n");
      fprintf(V.outfile,
        "            *           with: G(<eps>) = 0                              *\n");
      fprintf(V.outfile,
        "            *                 G  (X)   = sum of G(x[i]) ;  0 < i < n+1  *\n");
      fprintf(V.outfile,
        "            *                                    X = x[1]..x[n]         *\n");
      w_prec_in(w, true, &V);
      break;

    case 4:
      fprintf(V.outfile,
        "            *Typ4: syllable-ordering                                    *\n");
      fprintf(V.outfile,
        "            *      X < Y <==> | X |max < |Y|max or                      *\n");
      fprintf(V.outfile,
        "            *                 ( | X |max = | Y |max = k  ;              *\n");
      fprintf(V.outfile,
        "            *                         X = w1 max w2 max ... wk max wk+1 *\n");
      fprintf(V.outfile,
        "            *                         Y = v1 max v2 max ... vk max vk+1 *\n");
      fprintf(V.outfile,
        "            *                   and there exists a j:     0 < j < k+2   *\n");
      fprintf(V.outfile,
        "            *                   so that:   wi = vi        0 < i < j     *\n");
      fprintf(V.outfile,
        "            *                              wj < vj                     )*\n");
      fprintf(V.outfile,
        "            *           with: max is the largest element of XY with     *\n");
      fprintf(V.outfile,
        "            *                 respect to the precedence                 *\n");
      w_prec_in(w, true, &V);
      break;

    case 5:
      fprintf(V.outfile,
        "            *Typ5: Extension of Knuth- Bendix- ordering                 *\n");
      w_prec_in(w, true, &V);
      break;

   }
   if (!V.something_printed)
      fprintf(V.outfile,
        "            *                 Empty precedence                          *\n");
   fprintf(V.outfile,
     "            *                                                           *\n");
   fprintf(V.outfile,
     "            *************************************************************\n\n\n");
}  /**PRINT_ORDERING**/





print_start(set_of_rules, alphabet_, function_g_, ro_)
   regelmenge *set_of_rules;
   type_of_sigma alphabet_;
   g_type function_g_;
   g_type ro_;
{
   type_of_sigma alphabet;
   g_type function_g;
   g_type ro;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];
   for ( alpha = 0; alpha < omega; alpha++ )
      ro[alpha] = ro_[alpha];

   P_setcpy(alphabet, alphabet_);

   if (!once_changed)
   {
      print_strat(stdout);
      print_strat(temp_protocol);
      print_strat(temp_statistic);
   }
   fprintf(temp_protocol, "\n\n");
   fprintf(temp_statistic, "\n\n");
   if (!first)
   {
      print_status(temp_protocol);
      print_status(temp_statistic);
   }
   fprintf(temp_protocol, "\n\n");
   fprintf(temp_statistic, "\n\n");
   print_ordering(temp_protocol, ord_type, alphabet, function_g,
                  precedence_string);
   print_ordering(temp_statistic, ord_type, alphabet, function_g,
                  precedence_string);
   if (ord_type == 3)
   {
      print_weights(temp_protocol, alphabet, function_g);
      print_weights(temp_statistic, alphabet, function_g);
   }
   if (ord_type == 4)
   {
      print_rl_status(temp_protocol, alphabet, rl_status);
      print_rl_status(temp_statistic, alphabet, rl_status);
   }
   if (ord_type == 5)
   {
      print_weights(temp_protocol, alphabet, function_g);
      print_weights(temp_statistic, alphabet, function_g);
      print_ro(temp_protocol, alphabet, ro);
      print_ro(temp_statistic, alphabet, ro);
   }
   print_rules(temp_protocol, set_of_rules, "Set of rules :", '>',
               rule_history);
   print_rules(stdout, set_of_rules, "Set of rules :", '>',
               rule_history);
   print_rules(temp_statistic, set_of_rules, "Set of rules :", '>',
               rule_history);

}







print_overlap(outfile, compare1, compare2)
   FILE *outfile;
   regelmenge *compare1;
   regelmenge *compare2;
{  /**PRINT_OVERLAP**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : compare1, compare2                                   **/
   /**                                                                   **/
   /**     -glob. : output, temp_protocol                                **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : PRINT_OVERLAP schreibt das Ueberlappungspaar        **/
   /** -----------   compare1^.r, compare2^.r in die Dateien output      **/
   /**               und temp_protocol.                                  **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "\n       //////////////////////////////////////////////\n");
   fprintf(outfile,
           "                           OVERLAP                   \n");
   fprintf(outfile,
           "       //////////////////////////////////////////////\n");
   fprintf(outfile, "              %.*s --> %.*s\n",
           compare1->r.links.length, compare1->r.links.str,
           compare1->r.rechts.length, compare1->r.rechts.str);
   fprintf(outfile, "              %.*s --> %.*s\n",
           compare2->r.links.length, compare2->r.links.str,
           compare2->r.rechts.length, compare2->r.rechts.str);
   fprintf(outfile,
           "       //////////////////////////////////////////////\n");
}  /**PRINT_OVERLAP**/


print_pairs(outfile, cp1, cp2)
   FILE *outfile;
   wort cp1;
   wort cp2;
{  /**PRINT_OVERLAP**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : compare1, compare2                                   **/
   /**                                                                   **/
   /**     -glob. : output, temp_protocol                                **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : PRINT_OVERLAP schreibt das Ueberlappungspaar        **/
   /** -----------   compare1^.r, compare2^.r in die Dateien output      **/
   /**               und temp_protocol.                                  **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "\n\n       //////////////////////////////////////////////\n");
   fprintf(outfile,
           "                       CRITICAL_PAIR                 \n");
   fprintf(outfile,
           "       //////////////////////////////////////////////\n");
   fprintf(outfile, "              %.*s\n", cp1.length, cp1.str);
   fprintf(outfile, "              %.*s\n", cp2.length, cp2.str);
   fprintf(outfile,
     "       //////////////////////////////////////////////\n\n\n");
}  /**PRINT_OVERLAP**/


print_list(outfile, name_, list_x)
   FILE *outfile;
   char name_[256];
   simple_list *list_x;
{  /**PRINT_LIS**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : compare1, compare2                                   **/
   /**                                                                   **/
   /**     -glob. : output, temp_protocol                                **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : PRINT_OVERLAP schreibt das Ueberlappungspaar        **/
   /** -----------   compare1^.r, compare2^.r in die Dateien output      **/
   /**               und temp_protocol.                                  **/
   /**                                                                   **/
   /***********************************************************************/
   char name[256];
   simple_list *ptr;
   integer number;

   strcpy(name, name_);
   number = 1;
   ptr = list_x;
   fprintf(outfile,
     "       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n");
   fprintf(outfile, "       %s\n", name);
   fprintf(outfile, "       \"\"\"\"\"\"\"\"\"\"\"\"\n\n");
   while (ptr != NULL)
   {
      fprintf(outfile, "       %12d:  ", number);
      if (ptr->word.length == 0)
         fprintf(outfile, "<eps>\n");
      else
         fprintf(outfile, "%.*s\n", ptr->word.length, ptr->word.str);
      number++;
      ptr = ptr->next_x;
   }
   fprintf(outfile,
     "       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n");
}  /**PRINT_LIS**/




print_norms(outfile, links, rechts, norm_list1, norm_list2, cut_list)
   FILE *outfile;
   wort links;
   wort rechts;
   simple_list *norm_list1;
   simple_list *norm_list2;
   simple_list *cut_list;
{  /**PRINT_NORMS**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : compare1, compare2                                   **/
   /**                                                                   **/
   /**     -glob. : output, temp_protocol                                **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : PRINT_OVERLAP schreibt das Ueberlappungspaar        **/
   /** -----------   compare1^.r, compare2^.r in die Dateien output      **/
   /**               und temp_protocol.                                  **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n");
   fprintf(outfile, "       1. crit.word:  %.*s\n",
           links.length, links.str);
   print_list(outfile, "normal forms:", norm_list1);
   fprintf(outfile,
     "\n       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n");
   fprintf(outfile, "       2. crit.word:  %.*s\n",
           rechts.length, rechts.str);
   print_list(outfile, "normal forms:", norm_list2);
   fprintf(outfile, "\n\n");
   print_list(outfile, "cut_list    :", cut_list);
   fprintf(outfile, "\n\n");
}  /**PRINT_NORMS**/




print_iter_numb(outfile, count)
   FILE *outfile;
   int count;
{
   fprintf(outfile,
           "\n\n               ******************************\n");
   fprintf(outfile, "               %5d. Iterationsschritt\n", count);
   fprintf(outfile,
           "               ******************************\n\n\n\n");
}


print_iter_end(outfile, count)
   FILE *outfile;
   int count;
{
   fprintf(outfile,
           "\n\n               ##############################\n");
   fprintf(outfile, "               #  iteration stopped after   #\n");
   fprintf(outfile, "               #        %5d steps         #\n",
           count);
   fprintf(outfile,
           "               ##############################\n\n\n");
}


print_interrupt()
{
   printf("\007--->>  Example has not been finished yet !!!\n");
   printf("--->>  Change params ? Co(ntinue) ? St(op) ?\n\n");
}


print_no_start(ini_, pos, length)
   field ini_;
   range *pos;
   range length;
{
   field ini;

   memcpy(ini, ini_, sizeof(field));
   while (*pos < length && ini[*pos - 1] != ';')
      (*pos)++;
   printf("\007--->>  Example has not been started yet !!!\n");
   printf("--->>          RU(N) ?       EN(D) ?       \n\n");
}


print_set_nil()
{
   printf("\007--->>  Current set of rules is empty !!!\n");
   printf("--->>  Please enter :  NR:<integer>  !!!\n\n");
}


print_no_statistics()
{
   printf(
     "\007--->>  No protocols and no statistics have been taken yet !!!\n");
   printf(
     "--->>  Please enter :  RU(N)    to start a completion run !!!\n\n");
}


print_not_completed()
{
   printf(
     "\007--->>  The protocols and statistics have not been completed yet !!!\n");
   printf(
     "--->>  Please enter :  ST(OP)            to finish them         !!!\n\n");
}


print_illegal_letters()
{
   printf("\007--->>  Rules have illegal letters                 !!!\n");
   printf("--->>  Please look for the alphabet by :   SH:AL  !!!\n\n");
}


print_weights_not_def()
{
   printf("\007--->>  Weights are not defined !!!\n");
   printf("--->>  Please enter :  NW      !!!\n\n");
}


print_ro_not_def()
{
   printf("\007--->>  RO is not defined !!!\n");
   printf("--->>  Please enter :  WO:5      !!!\n\n");
}


print_precedence_incorrect()
{
   printf("\007--->>  Precedence is incorrect             !!!\n");
   printf("--->>  Defined relation not antisymmetric  !!!\n\n");
}


print_precedence_not_total()
{
   printf("\007--->>  Precedence definition is not total         !!!\n");
   printf("--->>  Please look for the alphabet by :   SH:AL  !!!\n\n");
}


print_precedence_not_total1()
{
   printf("\007--->>  Precedence definition is not total           !!!\n");
   printf("--->>  Please enter :  NP:SP  or  NP:AS  or  NP:AL  !!!\n\n");
}


print_symbols_not_def()
{
   /*writeln(chr(7),'--->>  Precedence is incorrect                    !!!');*/
   printf("\007--->>  Some symbols are not defined               !!!\n");
   printf("--->>  Please look for the alphabet by :   SH:AL  !!!\n\n");
}


print_rl_status_problems()
{
   printf("\007--->>  Status of some symbols defined inconsistent  !!!\n");
   printf("--->>  Please look for the ordering by :   SH:WO    !!!\n\n");
}


print_rule_not_exists(number)
   int number;
{
   printf("\007--->>  There is no rule with number   %7d   !!!\n",
          number);
   printf("--->>  Please look for the rules by :   SH:RU   !!!\n\n");
}


print_number_changed()
{
   printf("\007--->>  Rule numbering has been changed          !!!\n");
   printf("--->>  Please look for the rules by :   SH:RU   !!!\n\n");
}


cut_blanks(ini, length)
   field ini;
   int *length;
{  /**CUT_BLANKS**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : BUILD_RULE,               #*/
   /*#                                         GET_RULES,                #*/
   /*#                                         GET_ALPHABET,             #*/
   /*#                                         GET_VALUE                 #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : ini, length                                          #*/
   /*#                                                                   #*/
   /*#     -glob. : maxleng                                              #*/
   /*#                                                                   #*/
   /*# description : CUT_BLANKS entfernt alle in 'ini' vorkommende       #*/
   /*# -----------   Leerzeichen und passt length entsprechend an.       #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   integer j;
   integer i;


   *length = MAXLENG + 1;
   while (*length > 1 && ini[*length - 1] == ' ')
      (*length)--;
   if (ini[*length - 1] == ' ')
      (*length)--;

   j = 1;
   i = 1;
   while (i <= *length)
   {
      if (ini[i - 1] != ' ')
      {
         ini[j - 1] = ini[i - 1];
         i++;
         j++;
      }
      else
         i++;
   }
   j--;
   *length = j;
}  /**CUT_BLANKS**/


int find_file(name_, res_name, def_name_)
   f_n_type name_;
   f_n_type res_name;
   f_n_type def_name_;
{
   int result;
   f_n_type name;
   f_n_type def_name;
   integer i;
   integer j;
   FILE *f;
   integer status;
   char str1[256];

   f      = NULL;
   result = 1;

   for ( i = 0; name_[i] != '\0' && name_[i] != ' '; i++ )
      res_name[i] = name[i] = name_[i];
   res_name[i] = name[i] = '\0';

   for ( i = 0; def_name_[i] != '\0' && def_name_[i] != ' '; i++ )
      def_name[i] = def_name_[i];
   def_name[i] = '\0';

   if (f != NULL)
   {
      sprintf(str1, "%.63s", res_name);
      f = freopen(str1, "r+", f);
   }
   else
   {
      sprintf(str1, "%s", res_name);
      f = fopen(str1, "r+");
   }
   if (f == NULL)
   {
      /* datei res_name gab es noch nicht */
      sprintf(str1, "%s", res_name);
      f = fopen(str1, "w+");
      result = 98962; 
   }
   if (f == NULL)  
      result = 2;


   if (f != NULL)
      fclose(f);
   f = NULL;
   if (f != NULL)
      fclose(f);
   return (result);

}  /*find_file*/



show_special_pairs(outfile, pairs, set_of_rules, left, right)
   FILE *outfile;
   list_of_crit_words *pairs;
   regelmenge *set_of_rules;
   wort left;
   wort right;
{  /**SHOW_SPECIAL_PAIRS**/
   list_of_crit_words *ptr1;
   regelmenge *ptr2;
   char direction;
   boolean found;



   if (set_of_rules == NULL)
      print_set_nil();
   else
   {
      ptr2 = set_of_rules;
      found = false;

      while (!found && ptr2 != NULL)
      {
         while (ptr2->next_x != NULL
               && memcmp(ptr2->r.links.str, left.str, sizeof(kurz_zkette)) != 0)
            ptr2 = ptr2->next_x;
         if (memcmp(ptr2->r.links.str, left.str, sizeof(kurz_zkette)) == 0)
         {
            if (memcmp(ptr2->r.rechts.str, right.str, sizeof(kurz_zkette)) != 0)
               ptr2 = ptr2->next_x;
            else
               found = true;
         }
         else
            ptr2 = ptr2->next_x;
      }

      if (!found)
         print_wrong_rule();
      else if (ptr2->crit_words.pt == NULL)
      {
         fprintf(outfile,
           "\n       //////////////////////////////////////////////\n");
         fprintf(outfile,
           "                   NO CRITICAL_PAIRS                  \n");
         fprintf(outfile, "          caused by      :   %.*s",
                 ptr2->r.links.length, ptr2->r.links.str);
         fprintf(outfile, "  -->  ");
         if (ptr2->r.rechts.length == 0)
            fprintf(outfile, "<eps>\n");
         else
            fprintf(outfile, "%.*s\n",
                    ptr2->r.rechts.length, ptr2->r.rechts.str);
         fprintf(outfile,
           "       //////////////////////////////////////////////\n\n");
      }
      else
      {
         fprintf(outfile,
           "\n\n       //////////////////////////////////////////////\n");
         fprintf(outfile,
           "                     CRITICAL_PAIRS                  \n");
         fprintf(outfile, "          caused by      :   %.*s",
                 ptr2->r.links.length, ptr2->r.links.str);
         fprintf(outfile, "  -->  ");
         if (ptr2->r.rechts.length == 0)
            fprintf(outfile, "<eps>\n");
         else
            fprintf(outfile, "%.*s\n",
                    ptr2->r.rechts.length, ptr2->r.rechts.str);
         fprintf(outfile,
           "       //////////////////////////////////////////////\n");

         direction = ptr2->crit_words.mark;
         ptr1 = ptr2->crit_words.pt;
         fprintf(temp_protocol, "direction:%c\n", direction);
         while (ptr1 != NULL)
         {
            fprintf(outfile, "       overlap        :  %.*s\n",
                    ptr1->crit_word.length, ptr1->crit_word.str);
            if (direction == 'l')
            {
               fprintf(outfile, "       rule2          :  %.*s",
                       ptr1->rule_right->r.links.length,
                       ptr1->rule_right->r.links.str);
               fprintf(outfile, "  -->  ");
               if (ptr1->rule_right->r.rechts.length == 0)
                  fprintf(outfile, "<eps>\n");
               else
                  fprintf(outfile, "%.*s\n",
                          ptr1->rule_right->r.rechts.length,
                          ptr1->rule_right->r.rechts.str);
            }
            else
            {
               fprintf(outfile, "       rule2          :  %.*s",
                       ptr1->rule_left->r.links.length,
                       ptr1->rule_left->r.links.str);
               fprintf(outfile, "  -->  ");
               if (ptr1->rule_left->r.rechts.length == 0)
                  fprintf(outfile, "<eps>\n");
               else
                  fprintf(outfile, "%.*s\n",
                          ptr1->rule_left->r.rechts.length,
                          ptr1->rule_left->r.rechts.str);
            }

            fprintf(outfile, "       crit_word1     :  %.*s\n",
                    ptr1->crit_pair1.length, ptr1->crit_pair1.str);
            fprintf(outfile, "       crit_word2     :  %.*s\n",
                    ptr1->crit_pair2.length, ptr1->crit_pair2.str);
            fprintf(outfile,
              "       //////////////////////////////////////////////\n\n");

            if (direction == 'l')
            {
               direction = ptr1->next_left.mark;
               ptr1 = ptr1->next_left.pt;
            }
            else
            {
               direction = ptr1->next_right.mark;
               ptr1 = ptr1->next_right.pt;
            }
            fprintf(temp_protocol, "direction:%c\n", direction);
         }  /* while */

      }  /* else  */
   }  /* else  */

   /* else  */
}


int minimum(rule_numbers)
   number_list **rule_numbers;
{
   int result;
   number_list *min_number;
   number_list *numbers;
   boolean first;



   if ((*rule_numbers)->next_x == NULL)
   {
      result = (*rule_numbers)->number;
      *rule_numbers = NULL;
   }
   else
   {
      min_number = *rule_numbers;
      numbers = *rule_numbers;
      first = true;
      while (first && numbers->next_x != NULL)
      {
         if (numbers->next_x->number < min_number->number)
         {
            min_number = numbers;
            first = false;
         }
         numbers = numbers->next_x;
      }
      while (numbers->next_x != NULL)
      {
         if (numbers->next_x->number < min_number->next_x->number)
            min_number = numbers;
         numbers = numbers->next_x;
      }
      if (min_number == *rule_numbers)
      {
         if (first)
         {
            result = min_number->number;
            *rule_numbers = (*rule_numbers)->next_x;
         }
         else
         {
            result = min_number->next_x->number;
            min_number->next_x = min_number->next_x->next_x;
         }
      }
      else
      {
         result = min_number->next_x->number;
         min_number->next_x = min_number->next_x->next_x;
      }
   }
   return (result);
}




delete_rules(set_of_rules, rule_numbers)
   regelmenge **set_of_rules;
   number_list *rule_numbers;
{
   regelmenge *ptr;
   integer min;
   integer i;
   boolean deleted;
   boolean found;



   i = 1;
   deleted = false;
   found = true;
   ptr = *set_of_rules;
   while (rule_numbers != NULL && found)
   {

      /*PRINT_RULES(output,set_of_rules,'Set of rules :','>',rule_history);*/

      if (*set_of_rules == NULL)
      {
         found = false;
         while (rule_numbers != NULL)
         {
            print_rule_not_exists(rule_numbers->number);
            rule_numbers = rule_numbers->next_x;
         }
      }
      else
      {
         min = minimum(&rule_numbers);

         /*writeln('min: ',min);*/

         if (min == i)
         {
            *set_of_rules = (*set_of_rules)->next_x;
            ptr = ptr->next_x;
            i++;
            deleted = true;
         }
         else
         {
            while (min > i + 1 && ptr->next_x != NULL)
            {
               i++;
               ptr = ptr->next_x;
            }
            if (min == i + 1)
            {
               if (ptr->next_x != NULL)
               {
                  ptr->next_x = ptr->next_x->next_x;
                  i++;
                  deleted = true;
               }
               else
               {
                  found = false;
                  print_rule_not_exists(min);
                  while (rule_numbers != NULL)
                  {
                     print_rule_not_exists(rule_numbers->number);
                     rule_numbers = rule_numbers->next_x;
                  }
               }
            }
            else
            {
               found = false;
               print_rule_not_exists(min);
               while (rule_numbers != NULL)
               {
                  print_rule_not_exists(rule_numbers->number);
                  rule_numbers = rule_numbers->next_x;
               }
            }
         }
      }
   }
   if (deleted && *set_of_rules != NULL)
      print_number_changed();
}


rtest_lis(outfile, stat_par, strat)
   FILE *outfile;
   statistic_params stat_par;
   char strat;
{  /**RTEST_LIS**/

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
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "\n\n       ****************************************************\n");
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       *        REDUCE_TEST_KB%c (overlap)                 *\n",
     strat);
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       ****************************************************\n");
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       *%7d reduction steps were made                 *\n",
     stat_par.tot_normal_steps);
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       ****************************************************\n");
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       *%7d  reduction steps were saved               *\n",
     stat_par.tot_plus_steps);
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       ****************************************************\n\n\n\n\n");
   fprintf(outfile,
     "       ****************************************************\n");
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       *        REDUCE_TEST_KB%c (minimize)                *\n",
     strat);
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       ****************************************************\n");
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       *%7d reduction steps were made                 *\n",
     stat_par.tot_mnormal_steps);
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       ****************************************************\n");
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       *%7d  reduction steps were saved               *\n",
     stat_par.tot_mplus_steps);
   fprintf(outfile,
     "       *                                                  *\n");
   fprintf(outfile,
     "       ****************************************************\n\n\n");

}  /**RTEST_LIS**/


red_stat(outfile)
   FILE *outfile;
{
   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");
   fprintf(outfile,
     "       |              OVERLAP                   |                   MINIMIZE               |\n");
   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");
   fprintf(outfile,
     "       |     red. steps     |    saved steps    |     red. steps       |    saved steps    |\n");
   fprintf(outfile,
     "       -------------------------------------------------------------------------------\n");

   fprintf(outfile, "       |     %11d    |     %11d   |",
           normal_steps, plus_steps);
   fprintf(outfile, "       %11d    |     %11d   |\n",
           min_normal_steps, min_plus_steps);

   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n\n\n");
}


short_stat(outfile, stat_par)
   FILE *outfile;
   statistic_params stat_par;
{
   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");
   fprintf(outfile,
     "       |   crit.    |   pairs    |   new    |  total    |  norm     |  min      | elim     |\n");
   fprintf(outfile,
     "       |   pairs    |   elim.    |   rules  |  time sec |  time sec |  time sec | time sec |\n");
   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");

   fprintf(outfile, "       |  %9d |  %9d |  %7d",
           number_pairs, number_elim_pairs, number_rules);
   fprintf(outfile, " |  %8.3f |  %8.3f |  %8.3f | %8.3f |\n",
           all_time / 1000.0, all_norm_time / 1000.0,
           all_min_time / 1000.0, all_elim_time / 1000.0);

   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n\n");
}




over_stat(outfile, stat_par)
   FILE *outfile;
   statistic_params stat_par;
{  /**OVER_STAT**/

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
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");
   fprintf(outfile,
     "       | cr.pairs | el.pairs | |Ni| > 1 | |Ni| > 2 | fail. |   hit   |  add.co.  |  time   |\n");
   fprintf(outfile,
     "       |----------|----------|----------|----------|-------|---------|-----------|---------|\n");



   fprintf(outfile, "       | %8d | ", number_pairs);
   fprintf(outfile, "%8d | ", number_elim_pairs);
   fprintf(outfile, "%8d | %8d | ", length_greater1, length_greater2);
   if (norm_strategy == 3)
   {
      fprintf(outfile, "%5d", failed);
      fprintf(outfile, " |  %4d   | ", nfound);
      fprintf(outfile, "%7d   |  ", plus_overlap);
      fprintf(outfile, "%5.2f  |\n", all_norm_time / 1000.0);
   }
   else if (take_rules == 2)
   {
      fprintf(outfile, " --- ");
      fprintf(outfile, " |   %4d  | ", nfound);
      fprintf(outfile, "     ---  |  \n");
      fprintf(outfile, "%5.2f  |\n", all_norm_time / 1000.0);
   }
   else
   {
      fprintf(outfile, "%5d", failed);
      fprintf(outfile, " |    ---  |  ");
      fprintf(outfile, "%7d  |  ", plus_overlap);
      fprintf(outfile, "%5.2f  |\n", all_norm_time / 1000.0);
   }

   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");
}  /**OVER_STAT**/




mini_stat(outfile, stat_par)
   FILE *outfile;
   statistic_params stat_par;
{  /**MINI_STAT**/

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
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");
   fprintf(outfile,
     "       | mod.rul. |          | |Ni| > 1 | |Ni| > 2 | fail. |   hit   |           |  time   |\n");
   fprintf(outfile,
     "       |----------|----------|----------|----------|-------|---------|-----------|---------|\n");


   fprintf(outfile, "       | %8d | ", mod_rules);
   fprintf(outfile, "         | ");
   fprintf(outfile, "%8d | %8d | ", min_lg1, min_lg2);
   fprintf(outfile, "%5d |   %4d  |  ", min_failed, min_found);
   fprintf(outfile, "         |  %5.2f  |\n", all_min_time / 1000.0);

   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");

}  /**MINI_STAT**/




summary(statistic, stat_par, letter)
   FILE *statistic;
   statistic_params stat_par;
   char letter;
{  /**SUMMARY**/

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
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   stat_par.total_npairs *= 2;
   stat_par.total_lg1 -= stat_par.total_lg2;
   stat_par.tot_min_lg1 -= stat_par.tot_min_lg2;

   fprintf(statistic, "\n\n\n\n");
   fprintf(statistic,
     "       ****************************************************\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *     KB%c_STATISTIC   (critical_pair)              *\n",
     letter);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       ****************************************************\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  words had been reduced                   *\n",
     stat_par.total_npairs);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  words had 2 normal forms                 *\n",
     stat_par.total_lg1);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  words had more than 2 normal forms       *\n",
     stat_par.total_lg2);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  rules \"unnecessarily\" inserted           *\n",
     stat_par.total_failed);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  \"unnecessarily\" rules treated            *\n",
     stat_par.tot_plus_overlap);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  rules \"accidentaly\" not inserted         *\n",
     stat_par.total_found);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  pairs had been eliminated                *\n",
     stat_par.total_elim_pairs);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       ****************************************************\n\n\n\n\n\n\n");




   fprintf(statistic,
     "       ****************************************************\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *     KB%c_STATISTIC   (minimize)                   *\n",
     letter);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       ****************************************************\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  words had been reduced                   *\n",
     stat_par.tot_mrules);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  words had 2 normal forms                 *\n",
     stat_par.tot_min_lg1);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  words had more than 2 normal forms       *\n",
     stat_par.tot_min_lg2);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  rules \"unnecessarily\" inserted           *\n",
     stat_par.tot_min_failed);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7d  rules \"accidentaly\" not inserted         *\n",
     stat_par.tot_min_found);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       ****************************************************\n\n\n\n\n\n\n");

   fprintf(statistic,
     "       ****************************************************\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *     KB%c_STATISTIC   (time)                       *\n",
     letter);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       ****************************************************\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7.3f  sec for completion                       *\n",
     stat_par.tot_time / 1000.0);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7.3f  sec for normalizing the crit. pairs      *\n",
     stat_par.tot_norm_time / 1000.0);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7.3f  sec for minimizing                       *\n",
     stat_par.tot_min_time / 1000.0);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *%7.3f  sec for eliminating                      *\n",
     stat_par.tot_elim_time / 1000.0);
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       *                                                  *\n");
   fprintf(statistic,
     "       ****************************************************\n");

}


print_statistic(stat_par)
   statistic_params stat_par;
{  /**PRINT_STATISTIC**/
   if (varied || first)
   {
      if (!once_changed)
         print_status(stdout);
      print_status(temp_protocol);
      print_status(temp_statistic);
   }

   if (!overlap_statistic && !minimize_statistic)
   {
      short_stat(stdout, stat_par);
      short_stat(temp_protocol, stat_par);
      short_stat(temp_statistic, stat_par);
   }
   else
   {
      if (overlap_statistic)
      {
         over_stat(stdout, stat_par);
         over_stat(temp_protocol, stat_par);
         over_stat(temp_statistic, stat_par);
      }

      if (minimize_statistic)
      {
         mini_stat(stdout, stat_par);
         mini_stat(temp_protocol, stat_par);
         mini_stat(temp_statistic, stat_par);
      }

      printf("\n\n");
      fprintf(temp_protocol, "\n\n");
      fprintf(temp_statistic, "\n\n");
   }



   if (reduce_strategy == 5 && reduce_test)
   {
      red_stat(stdout);
      red_stat(temp_protocol);
      red_stat(temp_statistic);
   }





}




/* End. */
