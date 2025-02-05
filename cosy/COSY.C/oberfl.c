/* Output from p2c, the Pascal-to-C translator */
/* From input file "dekl.inc" */


#include "p2c.h"
#include "dekl.inc"
#include "inout.inc"

/* #include <sunwindow/window_hs.h> */

#include <time.h>
#include <sys/time.h>
#include <sys/timeb.h>
#include <sys/types.h>

/*#include <malloc.h>*/
/*#include <stdio.h>*/


   char    buf1[] = " ------------------------------------STATUS:------------------------------------------";
   char    buf2[] = "  CS  WO SR MR NS CN CP TR RS RT PS PC IP TH OS MS NL PL PR IN  IS     MN      MP    ";
   char    buf3[] = "  kbm 1  -  -  oo -  sf no bf -  fc no pe au -  -  -  -  -  +      10     500    2000 ";
   char    buf4[] = " -------------------------------------------------------------------------------------";




init_fonts_and_window()
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : diese p. initialisiert alle variablen, die fuer die **/
   /** -----------   font- und window-technik notwendig sind.            **/
   /**                                                                   **/
   /***********************************************************************/



   return;
}


int clock_x()
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : clock liefert die verbrauchte cpu-zeit              **/
   /** -----------   in millisekunden.                                   **/
   /**                                                                   **/
   /***********************************************************************/

   long   tcpu;

   tcpu = (int)( clock() / 1000 );
   return( tcpu );
}


char *new_prot_name(result)
   char *result;
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : new_prot_name liefert einen neuen protokolldatei-   **/
   /** -----------   namen. aufbau : protocol_dd.mm.yy_hh.mm      .      **/
   /**                                                                   **/
   /***********************************************************************/

   int         len;
   time_t      *ptloc, tloc;
   struct tm   *ptm;

   ptloc  = ( time_t* )malloc( sizeof( time_t ) );
   tloc   = time( ptloc );
   ptm    = localtime( ptloc );
   len    = sizeof( "prot_dd.mm.yy_hh.mm.rul" );
   strftime( result, len, "prot_%d.%m.%y_%H.%M.rul", ptm );
   result[len] = '\0';

   return( result );

}  /*new_prot_name*/


char *new_stat_name(result)
   char *result;
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : new_stat_name liefert einen neuen statistikdatei-   **/
   /** -----------   namen. aufbau : statistic_dd.mm.yy_hh.mm.rul  .     **/
   /**                                                                   **/
   /***********************************************************************/

   int         len;
   time_t      *ptloc, tloc;
   struct tm   *ptm;

   ptloc  = ( time_t* )malloc( sizeof( time_t ) );
   tloc   = time( ptloc );
   ptm    = localtime( ptloc );
   len    = sizeof( "stat_dd.mm.yy_hh.mm.rul" );
   strftime( result, len, "stat_%d.%m.%y_%H.%M.rul", ptm );
   result[len] = '\0';

   return( result );

}  /*new_stat_name*/


char *new_temp_prot_name(result)
   char *result;
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : new_temp_prot_name liefert einen neuen namen fuer   **/
   /** -----------   die temporaere protokolldatei.                      **/
   /**               aufbau : temp_protocol_dd_hh.mm.ss.rul  .           **/
   /**                                                                   **/
   /***********************************************************************/

   int         len;
   time_t      *ptloc, tloc;
   struct tm   *ptm;

   ptloc  = ( time_t* )malloc( sizeof( time_t ) );
   tloc   = time( ptloc );
   ptm    = localtime( ptloc );
   len    = sizeof( "tp_dd.mm_hh.mm.ss.rul" );
   strftime( result, len, "tp_%d.%m_%H.%M.%S.rul", ptm );
   result[len] = '\0';

   return( result );

}  /*new_temp_prot_name*/


char *new_temp_stat_name(result)
   char *result;
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : new_temp_stat_name liefert einen neuen namen fuer   **/
   /** -----------   die temporaere statistikdatei.                      **/
   /**               aufbau : temp_statistic_dd_hh.mm.ss.rul  .          **/
   /**                                                                   **/
   /***********************************************************************/

   int         len;
   time_t      *ptloc, tloc;
   struct tm   *ptm;

   ptloc  = ( time_t* )malloc( sizeof( time_t ) );
   tloc   = time( ptloc );
   ptm    = localtime( ptloc );
   len    = sizeof( "ts_dd.mm_hh.mm.ss.rul" );
   strftime( result, len, "ts_%d.%m_%H.%M.%S.rul", ptm );
   result[len] = '\0';

   return( result );

}  /*new_temp_stat_name*/

char *new_dead_name(result)
   char *result;
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : new_dead_name liefert einen neuen namen fuer   **/
   /** -----------   die temporaere statistikdatei.                      **/
   /**               aufbau : dead_dd_hh.mm.ss.rul  .          **/
   /**                                                                   **/
   /***********************************************************************/

   int         len;
   time_t      *ptloc, tloc;
   struct tm   *ptm;

   ptloc  = ( time_t* )malloc( sizeof( time_t ) );
   tloc   = time( ptloc );
   ptm    = localtime( ptloc );
   len    = sizeof( "dead_dd.mm_hh.mm.ss.rul" );
   strftime( result, len, "dead_%d.%m_%H.%M.%S.rul", ptm );
   result[len] = '\0';

   return( result );

}  /*new_dead_name*/



schreibe(str, pos, len)
   kurz_zkette str;
   int pos, len;
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : diese p. schreibt den string str von der laenge len **/
   /** -----------   in das statusfeld.                                  **/
   /**                                                                   **/
   /***********************************************************************/

   int   i, j;

   for ( i = pos, j = 0; j < len; i++, j++ )
      buf3[i] = str[j];

}


schreibe_auf()
{
   printf( "\n" );
   printf( "%s\n", buf1 );
   printf( "%s\n", buf2 );
   printf( "%s\n", buf3 );
   printf( "%s\n", buf4 );
   printf( "\n\n\n" );
}



clear_screen()
{
   printf("\f");
}


mod_screen_numb(pos, flag, val)
   int pos;
   boolean *flag;
   boolean val;
{
   *flag = val;
   if (*flag)
      aendere_status(pos, 3, "+", 1);
   else
      aendere_status(pos, 3, "-", 1);
}



wait_x(number)
   int number;
{
   integer time;

   time = clock_x();
   while (clock_x() < time + number) ;
}




aendere_status(x, y, str, len)
   int x;
   int y;
   kurz_zkette str;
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
   /**      -val. : x,y,str,len                                          **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : Diese P. bewegt den Cursor in Zeile y und Spalte x  **/
   /** -----------   im Statusfeld und schreibt dort dann den String str **/
   /**               mit Laenge len.                                     **/
   /**                                                                   **/
   /***********************************************************************/

   schreibe(str, x, len);

}


header()
{  /**header**/
   integer i;
   status__dollar_t status;


   clear_screen();

   init_fonts_and_window();
   /*----------------------------------------------------------------------------*/

   printf("\n\n");
   printf("    ********************************\n");
   printf("    *                              *\n");
   printf("    *          welcome to          *\n");
   printf("    *                              *\n");
   printf("    *                              *\n");
   printf("    *            cosy              *\n");
   printf("    *                              *\n");
   printf("    *                              *\n");
   printf("    *      a completion system     *\n");
   printf("    *                              *\n");
   printf("    *             for              *\n");
   printf("    *                              *\n");
   printf("    *       semi-thue-systems      *\n");
   printf("    *                              *\n");
   printf("    *                              *\n");
   printf("    *                              *\n");
   printf("    *                              *\n");
   printf("    *                              *\n");
   printf("    ********************************\n\n\n");
   printf("--->>  type 'h' or '?' for help !!!\n");


   /*----------------------------------------------------------------------------*/


}  /**header**/



good_bye()
{  /**good_bye**/



   printf("\n\n\n\n");
   printf("    ****************************\n");
   printf("    *                          *\n");
   printf("    *                          *\n");
   printf("    *       good-bye !!!       *\n");
   printf("    *                          *\n");
   printf("    *                          *\n");
   printf("    ****************************\n");
   printf("\n\n\n\n");


}  /**good_bye**/


scan_system_cmd(file_found_, kind)
   f_n_type file_found_;
   int kind;
{
   f_n_type file_found;
   integer  status;
   char     cmdstr[150];

   int         len;
   time_t      *ptloc, tloc;
   struct tm   *ptm;

   ptloc  = ( time_t* )malloc( sizeof( time_t ) );
   tloc   = time( ptloc );
   ptm    = localtime( ptloc );


   memcpy(file_found, file_found_, sizeof(f_n_type));

   switch (kind)
   {

    case 1:  /*command := 'dir *.*;*' ;*/
      printf( "   Witch files in witch directory should be listed ?\n\n" );
      printf( "      path/filemask : " );
      scanf( "%s", file_found );
      sprintf( cmdstr, "ls %s", file_found );
      status = system( cmdstr );
      break;

    case 2:  /*command := 'dir *;*' ;*/
      sprintf( cmdstr, "ls *.rul" );
      status = system( cmdstr );
      break;

    case 3:  /*command := 'delete ' + file_found;*/
      sprintf( cmdstr, "rm %s", file_found );
      status = system( cmdstr );
      break;

    case 4:  /*command := 'type ' + file_found;*/
      sprintf( cmdstr, "more %s", file_found );
      status = system( cmdstr );
      break;

    case 5:  /*command := 'print ' + file_found + '/dev=oky1';*/
    case 6:  /*command := 'print ' + file_found;*/
    case 7:  /*command := 'print ' + file_found + '/dev=bau12_dollar_printer1';*/
    case 8:  /*command := 'print temp_protocol/dev=oky1';*/
    case 9:  /*command := 'print temp_protocol';*/
    case 10: /*command := 'print temp_protocol/dev=bau12_dollar_printer1';*/
    case 11: /*command := 'print temp_stat/dev=oky1';*/
    case 12: /*command := 'print temp_statistic';*/
    case 13: /*command := 'print temp_statistic/dev=bau12_dollar_printer1';*/
      printf( "\007--> Drucken wird con COSY nicht mehr unterstuetzt !!!\n\n" );
      break;

    case 14:  /*command := 'copy temp_protocol' + ' file_found';*/
      sprintf( cmdstr, "cp %s %s", temp_protocol_file, file_found );
      status = system( cmdstr );
      break;

    case 15:  /*command := 'copy temp_statistic' + ' file_found';*/
      sprintf( cmdstr, "cp %s %s", temp_statistic_file, file_found );
      status = system( cmdstr );
      break;

    case 16:  /*command := 'purge temp_protocol';*/
      len = sizeof( "rm tp_dd.mm_hh.mm.ss.rul" );
      strftime( cmdstr, len, "rm tp_%d.%m_??.??.??.rul", ptm );
      cmdstr[len] = '\0';
      status = system( cmdstr );
      break;

    case 17:  /*command := 'purge temp_statistic';*/
      len = sizeof( "rm ts_dd.mm_hh.mm.ss.rul" );
      strftime( cmdstr, len, "rm ts_%d.%m_??.??.??.rul", ptm );
      cmdstr[len] = '\0';
      status = system( cmdstr );
      break;

    case 18:  /*command := 'show time';*/
      sprintf( cmdstr, "date" );
      status = system( cmdstr );
      break;

    case 19:  /*command := 'show user';*/
      sprintf( cmdstr, "who" );
      status = system( cmdstr );
      break;

    case 20:  /*command := 'show queue';*/
      sprintf( cmdstr, "lpq" );
      status = system( cmdstr );
      break;

   }

   printf("\n\n");

}  /*scan_system_cmd*/



/* End. */
