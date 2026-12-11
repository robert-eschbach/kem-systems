(in-package 'fast-parser)

#-clisp(require "scpa-general-tools")
; inserted 15.7.92

#-clisp(require "fast-p-grammar")  
; inserted 5.4.1991 ; corrected 6.4.1991 

#-clisp(require "fast-p-grammar-support")  
; inserted 10.4.1991

(provide "fast-p")
; changed 10.4 war (provide 'fast-parser-generator)
; moved here 15.7.92

(export '(pgen1 tpgen2 get-op op-shift-condition op-def op-prio op-assoc ))
                ; inserted 15.7.92                                      ; optimize-grammar-parse-tab inserted 15.7.92
; reformatted 15.7.92                                                   ; removed 30.7.92

; global user-vars moved to fast-p-grammar  

; terminal?, nonterminal?, get-rle1-list moved to fast-p-grammar 10.4.1991  

(defvar *follow-tab (make-hash-table)) 

(defun calc-follow (sym start-sym base terminals 
                        &optional first-search follow-search
                        &aux follow-set hv unsafe-follow unsafe-first
                   ) 
 (loop
  (multiple-value-bind (erg found)  
    (gethash sym *follow-tab)       ; schon vorgekommen ?
    (when found (return erg))
  )  
  (if (eq sym start-sym) (push nil follow-set))  ; dem Startsym kann immer eof oder eoi folgen 
  (push sym follow-search)        ; Wir suchen jetzt auch nach sym
  (dolist (ai base follow-set) ; Regelbasis durchgehen
   (dolist (rlaf (cdr ai))     ; rechte Seiten einer gemergten Regel durchgehen
    (setq rlaf (n-rule-r rlaf))  ; nur die Symbole einer rechten Seite interessieren    
    ; Es folgt loop zum Durchgehen der Symbole der einzelnen rechten Seite
    (loop (unless rlaf (return)) ; Ist die rechte Seite zu Ende -> Schleife verlassen
          (setq hv (pop rlaf))  ; geht eine rechte Seite durch      ; hv ist aktuelles Element der rechten Seite
          (when (eq hv sym)     ; wenn unser Symbol gefunden wird ...
            (if (car rlaf)         ; folgt etwas nach ?
              (if (terminal? (car rlaf) terminals)  ; ein Terminal ?
                (pushnew (car rlaf) follow-set)   ; ja -> fuege es zum follow-set
                                                  ; nein -> first(NT) muss berechnet werden  
                (if (member (car rlaf) first-search) 
                  (push (car rlaf) unsafe-first) 
                  (multiple-value-bind (more-follows more-unsafe-firsts more-unsafe-follows) 
                    (calc-first (car rlaf) start-sym base terminals first-search follow-search) 
                    (setq follow-set (union more-follows follow-set)  
                          unsafe-first (union more-unsafe-firsts unsafe-first)
                          unsafe-follow (union more-unsafe-follows unsafe-follow)
                    )
                  ) 
                )
              )                 ; folgt nichts nach interessieren uns die Nachfolger von head
              (if (member (car ai) follow-search)  ; suchen wir schon nach den Nachfolgern des heads ?
                (push (car ai) unsafe-follow) ; dann duerfen wir nicht noch tiefer gehen (Endlosschleife)  
                                              ; andererseits stimmt der direkte Ergebniswert nicht, ist unsafe
                (multiple-value-bind (more-follows more-unsafe-firsts more-unsafe-follows) 
                  (calc-follow (car ai) start-sym base terminals first-search follow-search) 
                  (setq follow-set (union more-follows follow-set)  
                        unsafe-first (union more-unsafe-firsts unsafe-first)
                        unsafe-follow (union more-unsafe-follows unsafe-follow)
                  )
                )
              )
            )
          )
    )
   )
  )  
  (when unsafe-follow 
    (setq unsafe-follow (remove sym unsafe-follow)) 
  )
  (if (or unsafe-follow unsafe-first)
    (return (values follow-set unsafe-first unsafe-follow))
    (return (values (setf (gethash sym *follow-tab) follow-set) unsafe-first unsafe-follow))
  )     
 )
)   
; new version 7.4.1991

(defvar *first-tab (make-hash-table))

(defun calc-first (sym start-sym base terminals    
                       &optional first-search follow-search
                       &aux first-set hv hv1 unsafe-follow unsafe-first
                  )                 
 (loop
  (multiple-value-bind (erg found)
    (gethash sym *first-tab)        ; schon vorgekommen ?
    (when found (return erg))       ; ja, dann Wert aus Tabelle zurueckgeben
  )   
  (if (terminal? sym terminals) (return (list sym)))    ; Ist es ein Terminal gib einen entsprechenden 
                                                        ; Ein-Element-Set zurueck
  (push sym first-search)   ; Wir suchen jetzt auch nach sym 
  ; sym ist an dieser Stelle also etwas, das ein Nichtterminal sein soll
  (setq hv1 (get-rle1-list sym base))   ; Erstmal brauchen wir dann die zugehoerige gemergte Regel
  (unless hv1 (error "no rules for ~a" sym))  ; Falls wir eine solche nicht finden, ist's ein Fehler
  (dolist (rlaf hv1)   ; Wir gehen nun die rechten Seiten der gefundenen Regel durch  
          ; changed 8.4.1991
    (setq rlaf (n-rule-r rlaf))  ; Dabei interessieren nur die Symbole einer rechten Seite 
    (if rlaf        ; Ist die rechte Seite vielleicht leer ?
      (progn (setq hv (first rlaf))   ; Wenn nein, schauen wir uns das erste Symbol an
             (if (terminal? hv terminals)  ; Ist es ein Terminal ?
                 (pushnew hv first-set)    ; Ja, dann fuegen wir es einfach zum Ergebnisset hinzu    
                                           ; wenn nein, muessen wir erst einmal feststellen,
                 (if (member hv first-search)  ;  ob wir schon danach suchen
                   (push hv unsafe-first) ; Ist dies der Fall, dann duerfen wir nicht noch tiefer gehen 
                                          ; (Endlosschleife). Andererseits wird der direkte Ergebniswert 
                                          ; unsafe.  
                   ; Im anderen Fall geht es mit der Berechnung der firsts dieses Symbols weiter
                   (multiple-value-bind (more-firsts more-unsafe-firsts more-unsafe-follows) 
                     (calc-first hv start-sym base terminals first-search follow-search) 
                     (setq first-set (union more-firsts first-set)  
                           unsafe-first (union more-unsafe-firsts unsafe-first)
                           unsafe-follow (union more-unsafe-follows unsafe-follow)
                     )
                   )
                 ) 
             )
      )              
      ; Falls die rechte Seite leer ist, suchen wir nach den Nachfolgern des heads, oder auch nicht, denn
      (if (member sym follow-search) ; falls wir schon nach den Nachfolgern des heads suchen,
        (push sym unsafe-follow) ; dann duerfen wir nicht noch tiefer gehen (Endlosschleife)  
                                 ; andererseits stimmt der direkte Ergebniswert nicht, ist unsafe
        (multiple-value-bind (more-firsts more-unsafe-firsts more-unsafe-follows) 
          (calc-follow sym start-sym base terminals first-search follow-search)  ; Nachfolger berechnen
          (setq first-set (union more-firsts first-set)  
                unsafe-first (union more-unsafe-firsts unsafe-first)
                unsafe-follow (union more-unsafe-follows unsafe-follow)
          )
        )  
      )  
      ; whole expression changed 8.4.1991
    )
  ) 
  (when unsafe-first 
    (setq unsafe-first (remove sym unsafe-first)) 
  )
  (if (or unsafe-follow unsafe-first)
    (return (values first-set unsafe-first unsafe-follow))
    (return (values (setf (gethash sym *first-tab) first-set) unsafe-first unsafe-follow))
  )     
 )
) 
; new version 7.4.1991
; some comments changed & inserted 8.4.1991

;-

(defun get-op (rle-side ext-op-tab &aux (count 1) hv (rl (length rle-side))) 
  (dolist (ai rle-side) 
    (setq hv (op-def ai count rl ext-op-tab))
    (when hv (return hv))        ; inserted 5.4.1991
    (incf count)
  )  
) 
; arglist changed 6.4.1991

(defun op-shift-condition (r az ext-op-tab)
  (let ((op-def1 (get-op r ext-op-tab))  
                           ; inserted 5.4.1991
        (op-def2 (op-def az 0 0 ext-op-tab))
       )                    ; inserted 5.4.1991
     (or (> (op-prio op-def2) (op-prio op-def1))
         (and (= (op-prio op-def2) (op-prio op-def1)) 
              (eq (op-assoc op-def2) 'right)  ; evtl. anderer Test
         )
     )   
  ) 
) 
; arglist changed 6.4.1991

(defun op-def (sym pos rl ext-op-tab &aux hv)   
                   ; default-Wert fuer pos und rl ist jeweils 0          
  (if (and (= pos 2) (= rl 2)) (setq pos 'rop)
    (if (and (= pos 2) (= rl 3)) (setq pos 'bop)  
      (if (and (= pos 1) (= rl 2)) (setq pos 'lop) 
        (unless (= pos 0) (setq pos 'irregular))
      )
    )
  )
  (if (eq pos 0)
    (progn (setq hv (assoc sym (cdr (assoc 'rop ext-op-tab))))
           (if hv (return-from op-def hv)) 
           (setq hv (assoc sym (cdr (assoc 'bop ext-op-tab))))
           (if hv (return-from op-def hv))  
           (setq hv (assoc sym (cdr (assoc 'irregular ext-op-tab))))
           (if hv (return-from op-def hv)) 
    ) 
    (progn (setq hv (assoc sym (cdr (assoc pos ext-op-tab))))
           (if hv (return-from op-def hv)) 
    ) 
  ) 
  nil 
) 
; arglist changed 6.4.1991

(defun op-prio (op-def)
  (second op-def) 
)   

(defun op-assoc (op-def)
  (third op-def)
)  

;;;;   
; Form der rule-base
;  ( ( NT n-rule ...) ...)
; Form der n-rule
;   ( index [ NT | T ] ...)
; | ( [ NT | T ] ... )

(defstruct fast-r
  (head)  
  (set)
  (rs) 
  (index)
)
 
(defun n-rule-r (n-rule)  
  "n-rule rechte Seite"
  (if (numberp (first n-rule))  
    (cdr n-rule)  
    n-rule
  ) 
)    

(defun n-rule-index (n-rule) 
  "n-rule Index"
  (and (numberp (first n-rule))  
       (first n-rule)  
  ) 
) 

(defun calc-fast-rules (base)
  "uebersetze rule-base in Liste von fast-rules"
  (let ((state-count 0) erg)  
    (declare (special state-count)) 
    (dolist (ai base (nreverse erg))
      (dolist (aj (cdr ai))
        (push (make-fast-r :head (car ai)
                           :rs (calc-fast-r-rs (n-rule-r aj))  
                           :index (n-rule-index aj)
              )
              erg
        ) 
      ) 
    ) 
  ) 
)  
; arglist changed 6.4.1991

(defun calc-fast-r-rs (rr &aux erg)  
  "uebersetze die rechte Seite einer n-rule in die rechte Seite einer fast-rule"
  (declare (special state-count))
  (dolist (ai rr)
    (push ai erg)
    (push (incf state-count) erg)
  ) 
  (nreverse erg)
) 

(defvar *sym-subs-tab (make-hash-table))

(defun sym-subs (sym fast-rules unresolved terminals &aux erg hv no-save) 
                                ; unresolved sollte beim Erstaufruf nil sein
 "berechne die NT first-syms von sym auf der Basis der fast-rules fast-rules"
 (loop    
  ; (format t "sym: ~a~%unresolved: ~a~%in-table: ~a~%" sym unresolved (gethash sym *sym-subs-tab))
  (multiple-value-bind (erg found)
    (gethash sym *sym-subs-tab)
    (when found (return erg))
  ) 
  (push sym erg) 
  (pushnew sym unresolved)
  (dolist (ai fast-rules erg)  
   (when (and (eq (fast-r-head ai) sym)
              (setq hv (first (fast-r-rs ai)))
         )  
    ; (format t "~a~%" hv)
    (if (and (nonterminal? hv terminals) (not (member hv erg)))  
                              ; inserted 5.4.1991
      (if (member hv unresolved)  
        (pushnew hv no-save)
        (multiple-value-bind (sub-erg no-save-l)     
          (sym-subs hv fast-rules unresolved terminals)
          (setq erg (union sub-erg erg))     ; inserted 5.4.1991
          (setq no-save (remove sym (union no-save-l no-save)))
        ) 
      )
    )
   )
  )   
  ; (format t "no-save: ~a~%erg: ~a~%~%" no-save erg)
  (return (values (if no-save erg (setf (gethash sym *sym-subs-tab) erg)) no-save))
 )
)  
; korrigiert 3.4.1991  
; arglist changed 6.4.1991

(defvar *sym-ac-tab (make-hash-table))

(defun sym-ac-set (sym fast-rules terminals)
 "berechne Aktionen fuer NT sym auf der Basis der fast-rules fast-rules"
 (loop
  (multiple-value-bind (erg found)
    (gethash sym *sym-ac-tab)
    (when found (return erg))
  ) 
  (let ((sym-subs (sym-subs sym fast-rules nil terminals)) erg hv) 
    (dolist (ai fast-rules)                ; inserted 5.4.1991
     (when (member (fast-r-head ai) sym-subs)
      (if (setq hv (first (fast-r-rs ai))) 
        (push (list hv (second (fast-r-rs ai))) erg)
        (push (list nil (fast-r-head ai) 0 (fast-r-index ai)) erg)
      ) 
     )
    )
    (return (setf (gethash sym *sym-ac-tab) erg)) 
  ) 
 )
)     
; arglist changed 6.4.1991
; 2er Aktion
; ( naechstes_Symbol naechster_Zustand )
; 4er Aktion
; comment corrected 15.7.92
; ( naechstes_Symbol_bzw._NIL reduziere_zu_NT pop_Anzahl Index_in_fn_tab )

(defun calc-st+ac-list (fast-rules start-sym terminals &aux erg rs state ue) 
  "berechnet states und zugehoerige Aktionen (st+ac-list)"  
  (push (cons 0 (sym-ac-set start-sym fast-rules terminals)) erg)
  (dolist (ai fast-rules erg)                    ; inserted 5.4.1991
   (setq rs (cdr (fast-r-rs ai)))
   (when rs
    (loop
     (setq state (pop rs))
     (setq ue (pop rs))   
     (unless ue (return))
     (push (cons state (cons (list ue (car rs)) (sym-ac-set ue fast-rules terminals))) erg) 
    )                                                                     ; inserted 5.4.1991
    (push (list state 
                (list nil (fast-r-head ai) (/ (length (fast-r-rs ai)) 2) 
                      (fast-r-index ai) (fast-r-stack-top ai)
                )
          ) 
          erg
    ) 
   )                                      
  ) 
)  
; reformatted 5.4.1991 
; arglist changed 6.4.1991
; Form von erg  (st+ac-list)
;  ((state action ...) ...)   

(defun fast-r-stack-top (fast-r &aux erg rs)  
  (setq rs (fast-r-rs fast-r))
  (loop 
    (unless rs (return (nreverse erg)))
    (push (pop rs) erg) 
    (pop rs)
  ) 
)

(defun calc-compact-st+ac (st+ac &aux ue-tab hv-tab hv) 
  "Aufloesen von Nichtdeterminismen in st+ac"
  (dolist (aj (cdr st+ac) (cons (car st+ac) (append hv-tab ue-tab)))
    (if (= (length aj) 2)
      (progn (setq hv (assoc (first aj) ue-tab))
             (if hv  
               (if (numberp (second hv)) 
                 (unless (= (second aj) (second hv))
                   (setf (second hv) (sort (list (second aj) (second hv)) #'<=))
                 )
                 (unless (member (second aj) (second hv) :test #'=) 
                   (setf (second hv) (sort (cons (second aj) (second hv)) #'<=)) 
                 )
               ) 
               (push (copy-list aj) ue-tab)  
             ) 
      ) 
      (push aj hv-tab)
    ) 
  )
)  
; korrigiert 3.4.1991

(defun calc-determin-st+ac-list (st+ac-list)  
  "berechnen der deterministischen st+ac-list ausgehend von state 0"
  (let ((act-state 0) state-stack act-st+ac action-tab 
        (states-bisher-tab (make-hash-table :test #'equal))
       )
   (setf (gethash 0 states-bisher-tab) t)
   (loop  
    (push (setq act-st+ac (calc-compact-st+ac (get-st+ac act-state st+ac-list)))
          action-tab
    )
    (dolist (ai (states-in act-st+ac)) 
      (unless (gethash ai states-bisher-tab)
        (setf (gethash ai states-bisher-tab) t)
        (push ai state-stack)
      )
    ) 
    (unless state-stack (return (nreverse action-tab)))
    (setq act-state (pop state-stack))
   )
  ) 
)
; new version 30.7.92
; moved here from fast-p-patch replacing A21.8.92

(defun get-st+ac (state st+ac-list &aux erg) 
  "st+ac von state state aus st+ac-list"
  (if (numberp state)
    (assoc state st+ac-list) 
    (progn
     (dolist (ai state)
      (setq erg (append (cdr (get-st+ac ai st+ac-list)) erg))
     ) 
     (cons state erg) 
    )
  ) 
) 

(defun states-in (st+ac &aux erg (erg-tab (make-hash-table :test #'equal)))
  "alle Zustaende in st+ac"
  (dolist (ai (cdr st+ac))
    (if (= (length ai) 2)
      (unless (gethash (second ai) erg-tab)
        (setf (gethash (second ai) erg-tab) t)
      )
    ) 
  )
  (maphash #'(lambda (key val) (declare (ignore val)) (push key erg)) erg-tab)
  erg 
)
; new version 30.7.92
; moved here from fast-p-patch replacing A21.8.92

(defun simple-zust-reducer (action-tab &aux (tp-tab (make-hash-table :test #'equal)) 
                                            (tr-tab (make-hash-table :test #'equal))
                                            hv (flag nil) (erg nil)
                           )
  "versucht die Zahl der Zustaende in der action-tab zu minimieren"
  (when (setq hv (assoc 0 action-tab))
    (setq action-tab (cons hv (delete hv action-tab :count 1)))
  )
  (dolist (ai action-tab)
    (multiple-value-bind (val found)
                         ; corrected 11.8.92
      (gethash (cdr ai) tp-tab)
      (if found
        (progn 
          (setf (gethash (car ai) tr-tab) val)
          (setq flag t)
        )
        (progn
          (setf (gethash (cdr ai) tp-tab) (car ai))
          (setf (gethash (car ai) tr-tab) (car ai))
          (push ai erg)
        )
      )
    )
  )
  (if flag 
    (simple-state-rename (nreverse erg) tr-tab)
    (nreverse erg)
  )
)
; Vorsicht destruktiv
; new version 30.7.92
; moved here from fast-p-patch replacing A21.8.92

(defun simple-state-rename (action-tab &optional (tr-tab nil) &aux (state-count 0))
  "benennt states mit natuerlichen Zahlen"
  (unless tr-tab 
    (setq tr-tab (make-hash-table :test #'equal))
    (setf (gethash 0 tr-tab) 0)   ; evtl. unnoetig
    (dolist (ai action-tab) 
      (unless (and (integerp (car ai)) (zerop (car ai)))
        (setf (gethash (car ai) tr-tab) (incf state-count))
      )
    )
  )
  (mapcar
    #'(lambda (ai)
        (cons (gethash (car ai) tr-tab)
          (mapcar #'(lambda (ak) 
                      (case (length ak)  
                        (2 (setf (second ak) (gethash (second ak) tr-tab)))
                        (3 (dolist (aj (third ak))
                             (when (= (length aj) 2)
                               (setf (second aj) (gethash (second aj) tr-tab))
                             )
                           )
                        )
                      )
                      ak
                    )
                  (cdr ai)
          )
        )
      )
    action-tab
  )
)
; Vorsicht destruktiv
; new version 30.7.92b
; moved here from fast-p-patch replacing A21.8.92

(defun make-parse-tab (st+ac-list)
  (make-array (list (length st+ac-list)) :initial-contents (mapcar #'cdr st+ac-list))
  ; changed 14.8.92 wegen kcl war (apply #'vector (mapcar #'cdr st+ac-list))
)   

;(defvar *parse-tab) 
; vorlaeufig noch erhalten (5.4.1991)

; *default-grammar moved to fast-p-grammar-support 10.4.1991 
 
(defun pgen1 (&key (grammar (make-grammar)) 
                   (start-sym (get-start-sym grammar))
                   (base (get-rle-base grammar))
                   (terminals (get-terminals grammar))
                   (ext-op-tab (get-ext-op-tab grammar))  
                   (improve-grammar t) (compile-grammar nil)
             )     ; inserted 6.4.1991 ; inserted 6.4.1991 uncommented 15.7.92      
  "parser-gen-top-level-Funktion"   
  (when improve-grammar
   (case improve-grammar
    (force (improve-grammar grammar :force-improve t) (setq base (get-rle-base grammar))) 
    (t (improve-grammar grammar) (setq base (get-rle-base grammar))) 
   ) 
  )
  ; inserted 6.4.1991                                         
  (clrhash *sym-subs-tab)
  (clrhash *sym-ac-tab) 
  (setf *default-grammar grammar)
  ; moved here 6.4.1991
  ;(setq *parse-tab ...) ; removed 6.4.1991  
  (setf (grammar-parse-tab grammar)
   (make-parse-tab
    (simple-state-rename  
    ;(simple-zust-reducer        ; vorlaeufig wegen Effekt-Laufzeit-Tradeoff
      (st+ac-list-ac-transform 
       (simple-zust-reducer 
        (calc-determin-st+ac-list (calc-st+ac-list (calc-fast-rules base) start-sym terminals))
       )                            
       start-sym base terminals ext-op-tab
      )               
    ;)
    )
   )
  )
  (when compile-grammar (compile-grammar grammar))   
  ; inserted 6.4.1991 uncommented 15.7.92 
  (grammar-parse-tab grammar)    
  ; inserted 6.4.1991 instead of *parse-tab
)  
; new version 5.4.1991

(defun tpgen2 (&key (grammar (make-grammar)) 
                    (start-sym (get-start-sym grammar))
                    (base (get-rle-base grammar))
                    (terminals (get-terminals grammar))
                    (ext-op-tab (get-ext-op-tab grammar))  
                    (improve-grammar t)  (compile-grammar nil)
               &aux ln                   ; uncommented 15.7.92
              )    
  "parser-gen-top-level-Funktion"   
  (when improve-grammar 
   (format t "Trying to improve grammar...")
   (case improve-grammar
    (force (improve-grammar grammar :force-improve t) (setq base (get-rle-base grammar))) 
    (t (improve-grammar grammar) (setq base (get-rle-base grammar))) 
   ) 
   (format t "done~%")
  )
  (clrhash *sym-subs-tab)
  (clrhash *sym-ac-tab)  
  (setq ln base)      
  (act1 "starting translation of the rule-base into fast-rules..." "done~%" calc-fast-rules)  
  (act1 "starting calculation of states and actions..." "done~%" calc-st+ac-list start-sym terminals)
  (act1 "starting calculation of deterministic states&actions-tab..." "done~%" calc-determin-st+ac-list)   
  (act1 "starting reduction of the state space..." "done~%" simple-zust-reducer)
  (act1 "starting expansion of reduce actions & conflict detection..." "done~%"
    st+ac-list-ac-transform start-sym base terminals ext-op-tab
  )
  ;(act1 "starting second state space reduction..." "done~%" simple-zust-reducer)
  (act1 "starting renaming of the states..." "done~%" simple-state-rename)  
  (act1 "making parse-tab..." "done~%" make-parse-tab)   
  (setf *default-grammar grammar)
  (setf (grammar-parse-tab grammar) ln)
  (when compile-grammar 
    (format t "compiling grammar...") (compile-grammar grammar) (format t "done~%")
  ) 
  ; changed 15.7.92 war ; (when compile-grammar (compile-grammar grammar))   
  ln
) 
; new version 6.4.1991
; moved here from fast-p-test 15.7.92

; Die folgenden Funktionen und Makros er"offnen die M"oglichkeit
; dynamischer Konfliktaufl"osung f"ur alle Konfliktarten 

(defun checked-dynamic-action (action)
  (dolist (ai (third action) action)
    (when (and (= (length ai) 2) (not (eq ai (car (third action)))))
      (setf (third action) (delete ai (third action) :count 1))
      (if (= (length (first (third action))) 2)
        (unless (equal ai (first (third action)))
          (warn "found different shift-actions ~a and ~a in a dynamic-action"
            ai (first (third action))
          )
          ; waere mehr ein internal-error
        )
        (push ai (third action))
      )
      (return (checked-dynamic-action action))
    )
  )
)
; new 5.7.92

(defun describe-action-actions (action)
  (case (length action)
    (2 (format t "   shift and go to state ~a~%" (second action)))
    (3 (dolist (al (third action)) (describe-action-actions al)))
    ((4 5) (format t "   reduce to ~s <~a>~%" (second action) (fourth action)))
  )
)
; new 5.7.92

(defun describe-conflict (state az on-stack &rest actions)
  (format t " In state ~s, next sym ~s, ~s on the stack,\
 you can do the following actions:~%" state az on-stack
  )
  (dolist (ai actions) (describe-action-actions ai))
)
; new 5.7.92   

(defmacro mark-mark-action1 ()
  ";;i"
  '(let ((am (assoc az dynamic-actions)))
    (when am
      (warn "mark-mark-conflict detected !!~%")
      (describe-conflict (car ai) az on-stack am new-action)
      (unless (equal on-stack (second am))
        (warn "on-stack-slot is different: ~a vs. ~a" on-stack (second am))
      )
      (setf (third new-action) (append (third new-action) (third am)))
      (setq dynamic-actions (delete am dynamic-actions :count 1))
    )
    (push (checked-dynamic-action new-action) dynamic-actions)
  )
)
; new 5.7.92

(defmacro intern-reduce-conflict-detect ()
  ";;i"
  '(and (eq (car am) (car new-action))
        (not (and (eq (second am) (second aj))
                  (eq (third am) (third aj))
                  (eq (fourth am) (fourth aj))
             )
        )
   )
)
; new 15.7.92

(defmacro conflict-mark-action1 ()
  ";;i"
  '(progn
     (setq new-action
       (list az on-stack
         (list conflict-action 
           (list az (second aj) (third aj) (fourth aj)) 
         ) 
       )
       ; next-sym on-stack (list shift-action reduce-action)
     )
     (describe-conflict (car ai) az on-stack new-action)
                                                       ; corrected 7.7.92
     (format t
" Could not statically resolve this conflict,
  but it is marked for dynamic resolve.~%"
; string layout changed 15.7.92
     )
     (dolist (am reduce-actions)
       (when (intern-reduce-conflict-detect)
             ; changed 15.7.92
         (warn "reduce-reduce-shift-conflict detected !!")
         (describe-conflict (car ai) az on-stack am new-action)
         (nconc (third new-action) (list am))
         (return)
       )
       ; reformatted 15.7.92 
     )
     (setq shift-actions (delete conflict-action shift-actions :count 1))
     (mark-mark-action1)
   )
)
; new version 5.7.92

(defmacro push-reduce-action1 ()
  ";;i"
  '(progn           
     (setq new-action (list az (second aj) (third aj) (fourth aj))) 
                            ; Zeichen reduziere_nach pop_anz index
     (if
       (dolist (am reduce-actions nil)
         (when (intern-reduce-conflict-detect)
              ; changed 15.7.92
           (warn "reduce-reduce-conflict detected !!")
           (describe-conflict (car ai) az on-stack new-action am)
           (setq new-action (list az on-stack (list new-action am)))
                                  ; next-sym on-stack (list reduce-action reduce-action)
           (setq reduce-actions (delete am reduce-actions :count 1))
           (return t)
         )
       )
       ; reformatted 15.7.92 
      (mark-mark-action1)
      (let ((am (assoc az dynamic-actions)))
        (if am
          (progn
            (warn "mark-reduce-conflict detected !!")
            (describe-conflict (car ai) az on-stack am new-action)
            (setq new-action
              (list az on-stack (append (third am) (list new-action)))
            )
            (unless (equal on-stack (second am))
              (warn "on-stack-slot is different: ~a vs. ~a" on-stack (second am))
            )
            (setq dynamic-actions (delete am dynamic-actions :count 1))
            (push (checked-dynamic-action new-action) dynamic-actions)
          )
          (push new-action reduce-actions)  
        )     
      )
     )    
   ) 
)
; new version 5.7.92

(defun st+ac-list-ac-transform (st+ac-list start-sym base terminals ext-op-tab  
                                &aux shift-actions reduce-forms reduce-actions 
                                     conflict-action on-stack erg new-action
                                     dynamic-actions
                               ) 
  "expandiert die reduce-Formen und untersucht auf Konflikte"  
  (clrhash *first-tab)
  (clrhash *follow-tab) 
  (dolist (ai st+ac-list (nreverse erg))
    (setq shift-actions nil reduce-forms nil reduce-actions nil dynamic-actions nil)
    (dolist (aj (cdr ai))
      (if (= (length aj) 2)
        (push aj shift-actions)  
        (push aj reduce-forms)
      )  
    )
    (dolist (aj reduce-forms)
      (dolist (az (calc-follow (second aj) start-sym base terminals))
        (setq on-stack (fifth aj))
        (if (setq conflict-action (assoc az shift-actions))  
          (progn 
            (format t "~&shift-reduce-conflict detected !! Trying to resolve...~%")
                       ; ~% inserted 14.7.92 changed to ~& 15.7.92
            (if (get-op on-stack ext-op-tab)
              (progn
                (if (op-shift-condition on-stack az ext-op-tab) 
                  (format t " Decided to shift ~s when ~s is on the stack in state ~s.~%" 
                          az on-stack (car ai)
                  )
                  (progn 
                    (setq shift-actions (delete conflict-action shift-actions :count 1))
                    (format t " Decided to reduce ~s to ~s when next char is ~s in state ~s~%"
                            on-stack (second aj) az (car ai)
                    )
                    (push-reduce-action1) ;{1} 
                  )
                )  
              ) 
              (conflict-mark-action1)
            )
          ) 
          (push-reduce-action1) ;{1}
        ) 
      ) 
    )
 ; (format t "for ~a : ~a~%" (car ai) (append dynamic-actions reduce-actions shift-actions))
    (push (cons (car ai) (append dynamic-actions reduce-actions shift-actions)) erg)
  ) 
)
; new version 5.7.92

