

/* Include file oberfl.c from inout.c */

extern int clock_x(void);

extern char *new_prot_name(char *result);

extern char *new_stat_name(char *result);

extern char *new_temp_prot_name(char *result);

extern char *new_temp_stat_name(char *result);

extern char *new_dead_name(char *result);

extern schreibe(char *str, int pos, int len);

extern schreibe_auf(void);

extern init_fonts_and_window(void);

extern clear_screen(void);

extern mod_screen_numb(int pos, boolean *flag, boolean val);

extern header(void);

extern good_bye(void);

extern scan_system_cmd(char *file_found_, int kind);


/* End. */
