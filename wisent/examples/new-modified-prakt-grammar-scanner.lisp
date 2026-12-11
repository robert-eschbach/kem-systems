(IN-PACKAGE (QUOTE USER))

(PROGN
  (SETF (GET 'MODIFIED-PRAKT-GRAMMAR-SCAN
             'SCANNER-GENERATOR::SCAN-TAB-AR)
        (MAKE-ARRAY '(26)
                    :INITIAL-CONTENTS
                    (LIST
                      #(NIL NIL NIL NIL NIL NIL NIL NIL NIL 7 7 NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL 7 16 NIL 9 NIL 6 16 NIL 2 25 16 16 23 16 16
                        16 13 3 3 3 3 3 3 3 3 3 22 18 17 16 8 16 16 10 10 10 10
                        10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10
                        10 10 10 10 4 16 1 16 24 16 10 10 10 10 10 10 10 10 10
                        10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 NIL
                        16 NIL 16 NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL)
                      NIL
                      NIL
                      #(NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL 11 11 NIL NIL NIL NIL
                        NIL NIL NIL 12 NIL NIL 3 3 3 3 3 3 3 3 3 3 NIL NIL NIL
                        NIL NIL NIL NIL 10 10 10 10 10 10 10 10 10 10 10 10 10
                        10 10 10 10 10 10 10 10 10 10 10 10 10 NIL NIL NIL NIL
                        12 NIL 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10
                        10 10 10 10 10 10 10 10 10 10 NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL)
                      NIL
                      NIL
                      #(6 6 6 6 6 6 6 6 6 6 5 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6 6
                        6 6 6 6)
                      #(NIL NIL NIL NIL NIL NIL NIL NIL NIL 7 7 NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL 7 NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL)
                      '(17)
                      NIL
                      '(13)
                      NIL
                      #(NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL 10 10 10 10 10 10 10 10 10 10
                        NIL NIL NIL NIL NIL NIL NIL 10 10 10 10 10 10 10 10 10
                        10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 NIL
                        NIL NIL NIL NIL NIL 10 10 10 10 10 10 10 10 10 10 10 10
                        10 10 10 10 10 10 10 10 10 10 10 10 10 10 NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL)
                      #(NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL 11 11 NIL NIL NIL NIL
                        NIL NIL NIL 12 NIL NIL 10 10 10 10 10 10 10 10 10 10
                        NIL NIL NIL NIL NIL NIL NIL 10 10 10 10 10 10 10 10 10
                        10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 NIL
                        NIL NIL NIL 12 NIL 10 10 10 10 10 10 10 10 10 10 10 10
                        10 10 10 10 10 10 10 10 10 10 10 10 10 10 NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL)
                      '(17)
                      NIL
                      '(17)
                      #(NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL 16 NIL 16 16 NIL 16 NIL NIL NIL 16
                        16 NIL 16 16 16 15 15 15 15 15 15 15 15 15 15 NIL NIL
                        16 16 16 16 16 14 14 14 14 14 14 14 14 14 14 14 14 14
                        14 14 14 14 14 14 14 14 14 14 14 14 14 NIL NIL NIL 16
                        16 16 14 14 14 14 14 14 14 14 14 14 14 14 14 14 14 14
                        14 14 14 14 14 14 14 14 14 14 NIL NIL NIL 16 NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL)
                      NIL
                      NIL
                      NIL
                      #(NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL 20 NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL)
                      #(NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL 21 NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL 19 NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL NIL
                        NIL NIL NIL NIL)
                      NIL
                      NIL
                      NIL)))
  (LET ((SCANNER-GENERATOR::TAB-AR
          (GET 'MODIFIED-PRAKT-GRAMMAR-SCAN
               'SCANNER-GENERATOR::SCAN-TAB-AR))
        SCANNER-GENERATOR::ENTRY)
    (DOTIMES (SCANNER-GENERATOR::AI (LENGTH SCANNER-GENERATOR::TAB-AR))
             (WHEN
               (CONSP
                 (SETQ SCANNER-GENERATOR::ENTRY (SVREF
                                                  SCANNER-GENERATOR::TAB-AR
                                                  SCANNER-GENERATOR::AI)))
               (SETF (SVREF SCANNER-GENERATOR::TAB-AR SCANNER-GENERATOR::AI)
                     (SVREF SCANNER-GENERATOR::TAB-AR
                            (CAR SCANNER-GENERATOR::ENTRY))))))
  (DEFUN MODIFIED-PRAKT-GRAMMAR-SCAN
         (SCANNER-GENERATOR::INPUT &AUX
                                   SCANNER-GENERATOR::NEXT-STATE
                                   (SCANNER-GENERATOR::HV NIL)
                                   (SCANNER-GENERATOR::LAST-SUCCESS-STATE-T NIL)
                                   SCANNER-GENERATOR::SET-BACK-VAL
                                   (SCANNER-GENERATOR::TAB-AR
                                     (GET 'MODIFIED-PRAKT-GRAMMAR-SCAN
                                          'SCANNER-GENERATOR::SCAN-TAB-AR)))
         (SETQ SCANNER-GENERATOR::NEXT-STATE 0)
         (LOOP
           (WHEN
             (SETQ SCANNER-GENERATOR::HV (SVREF
                                           #(NIL #\] #\( (NUMBER NAME) #\[
                                             IGNORE NIL IGNORE (#\> OPERATOR)
                                             #\# NAME NAME NIL (NUMBER NAME)
                                             NIL OPERATOR OPERATOR
                                             (#\< OPERATOR) #\; |:=| DP-F NIL
                                             #\: #\, #\_ #\))
                                           SCANNER-GENERATOR::NEXT-STATE))
             (SETQ SCANNER-GENERATOR::LAST-SUCCESS-STATE-T SCANNER-GENERATOR::HV
                   SCANNER-GENERATOR::SET-BACK-VAL (GET-INPUT-SET-BACK-VAL
                                                     SCANNER-GENERATOR::INPUT))
                   )
           (UNLESS (INPUT-LEFT1 SCANNER-GENERATOR::INPUT)
                   (RETURN
                     (IF SCANNER-GENERATOR::HV
                         (VALUES SCANNER-GENERATOR::HV
                                 (GET-INPUT-ACT-STR SCANNER-GENERATOR::INPUT)
                                 SCANNER-GENERATOR::INPUT)
                         (IF SCANNER-GENERATOR::LAST-SUCCESS-STATE-T
                             (PROGN
                               (SET-INPUT-BACK SCANNER-GENERATOR::INPUT
                                               SCANNER-GENERATOR::SET-BACK-VAL)
                               (VALUES SCANNER-GENERATOR::LAST-SUCCESS-STATE-T
                                       (GET-INPUT-ACT-STR
                                         SCANNER-GENERATOR::INPUT)
                                       SCANNER-GENERATOR::INPUT))
                             (VALUES NIL
                                     (GET-INPUT-ACT-STR
                                       SCANNER-GENERATOR::INPUT)
                                     SCANNER-GENERATOR::INPUT
                                     'SCANNER-GENERATOR::NO-TERM-NODE-FAIL)))))
           (IF (VECTORP
                 (SETQ SCANNER-GENERATOR::NEXT-STATE (SVREF
                                                       SCANNER-GENERATOR::TAB-AR
                                                       SCANNER-GENERATOR::NEXT-STATE))
                       )
               (SETQ SCANNER-GENERATOR::NEXT-STATE (SVREF
                                                     SCANNER-GENERATOR::NEXT-STATE
                                                     (CHAR-CODE
                                                       (INPUT-POP1
                                                         SCANNER-GENERATOR::INPUT))))
                     
               (INPUT-POP1 SCANNER-GENERATOR::INPUT))
           (UNLESS SCANNER-GENERATOR::NEXT-STATE
                   (RETURN
                     (IF SCANNER-GENERATOR::LAST-SUCCESS-STATE-T
                         (PROGN
                           (SET-INPUT-BACK SCANNER-GENERATOR::INPUT
                                           SCANNER-GENERATOR::SET-BACK-VAL)
                           (VALUES SCANNER-GENERATOR::LAST-SUCCESS-STATE-T
                                   (GET-INPUT-ACT-STR SCANNER-GENERATOR::INPUT)
                                   SCANNER-GENERATOR::INPUT))
                         (VALUES NIL
                                 (GET-INPUT-ACT-STR SCANNER-GENERATOR::INPUT)
                                 SCANNER-GENERATOR::INPUT
                                 'SCANNER-GENERATOR::NO-SUCCESOR-NODE)))))))
