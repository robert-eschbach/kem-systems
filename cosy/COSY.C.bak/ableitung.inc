

/* Include file ableitung.c from knuthbend.c */













/* Prozedur- und Funktionsdeklarationen des Moduls ableiten.pas. */



extern einfuege(wort l, wort r, regelmenge **regeln);

extern wort links(regel r);

extern wort rechts(regel r);

extern int len(wort w);

extern einfuegen_sortiert(regel rule, regelmenge **liste, int meth);

extern sortieren(regelmenge *regeln, regelmenge **neue_regeln, int meth);

extern int input_ableitungsmethode(void);

extern preproc_fuer_ableiten(int methode, regelmenge **regeln);

extern ableiten(regelmenge *regeln_, wort eingabe, wort *normalform, int methode_, boolean *aenderung);

extern einfuegen(regelmenge *regeln, regelmenge **menge, int methode);


/* End. */
