(in-package 'fast-parser)

(provide "grammar-trans")

#-clisp(require "fast-p-grammar")

#-clisp(require "scpa-general-tools")  

(export '(read-grammar-rule-base))
          ; changed 6.4.1991 war read-grammar ; +fn-tab removed 6.4.1991 
          ; improve-grammar removed 10.4.1991
; reformatted 15.7.92

(defun grammar-rule-head (gr-rule)  
  "Selektor: Regelkopf"
  (car gr-rule)
)  

(defun grammar-rule-right-sides (gr-rule)  
  "Selektor: rechte Seiten"
  (cdr gr-rule)
)  

(defun make-grammar-rule (&key head right-sides index) 
  "Konstruktor: Grammatik-Regel"  
  (if index  
    (progn
      (unless (numberp index) (error "index ~s is not a number" index))
      (cons head (mapcar #'(lambda (ai) (cons index ai)) right-sides))
    )
    (cons head right-sides) 
  )
) 

(defun singlify-right-sides (gr-rules &aux erg)   
  "rechte Seiten auf mehrere Regeln aufteilen"
  (dolist (ai gr-rules erg)
    (dolist (aj (grammar-rule-right-sides ai))
      (push (make-grammar-rule :head (grammar-rule-head ai) :right-sides (list aj)) erg)
    ) 
  ) 
)   

(defun make-grammar-sym (expr head &optional (number 0))
  (gensym (grammar-sym-name expr head number))
) 
; new version 8.4.1991

; moved charlist-to-string to general-tools 15.7.92

(defun grammar-sym-name (expr head &optional (number 0))
  (if (consp expr)
    (case (car expr)
      (* (concatenate 'string "*" (grammar-sym-name (second expr) head)))
      (+ (concatenate 'string "+" (grammar-sym-name (second expr) head)))
      (list-with-trenner
        (case number
          (0 (concatenate 'string "trenner-list-" (grammar-sym-name (second expr) head)))
          (1 (concatenate 'string "trenner-list-sub-nonterminal-" (grammar-sym-name (second expr) head)))
          (t (error "grammar-sym-name>> lost number for list-with-trenner. May be an internal system error"))
        )
      )
      (? (concatenate 'string "?" (grammar-sym-name (second expr) head)))
      (and (charlist-to-string (cdr expr)))
      (new-token (concatenate 'string "a-subnonterminal-for-" (symbol-name head)))
                              ; corrected 16.8.92 scheint bisher nie benutzt worden zu sein
      (t (error "grammar-sym-name>> unexpected grammar expression ~a" expr))
    )
    (if (symbolp expr) 
      (symbol-name expr) 
      (error "grammar-sym-name>> unexpected grammar expression ~a" expr)
    )  
  ) 
)
; new 8.4.1991 

(defun rule-transer (gr-rules &aux erg act-rule act-head act-right-side act-before ai hv hv1)
  "Regeldarstellung transformieren"
  (loop (unless gr-rules (return erg))
        (setq act-rule (pop gr-rules))
        (setq act-head (grammar-rule-head act-rule))
        (setq act-right-side (car (grammar-rule-right-sides act-rule)))  
        (setq act-before nil)
        (loop (unless act-right-side 
                (push (make-grammar-rule :head act-head :right-sides (list (reverse act-before))) erg)
                (return)
              ) 
              (setq ai (pop act-right-side))
              (if (listp ai)
                (case (car ai)
                  (or (if (cdr ai)
                        (if (cddr ai) 
                          (progn (push (make-grammar-rule 
                                         :head act-head 
                                         :right-sides 
                                           (list (append (reverse act-before) 
                                                         (cons (cons 'or (cddr ai))
                                                               act-right-side
                                                         )
                                                 )
                                           )
                                       )
                                       gr-rules
                                 ) 
                                 (push (second ai) act-right-side) 
                          ) 
                          (push (second ai) act-right-side) 
                        ) 
                        (error "empty or")
                      ) 
                  ) 
                  (* (setq hv (make-grammar-sym ai act-head))
                     (push hv act-right-side) 
                     (push (make-grammar-rule :head hv :index 10000 :right-sides (list nil)) gr-rules)
                     (if (second ai)
                       (push (make-grammar-rule :head hv :index 10001 :right-sides (list (list (second ai) hv))) gr-rules)  
                       (warn "(* nil) replaced by empty token") 
                     )
                  )
                  (+ (setq hv (make-grammar-sym ai act-head))
                     (push hv act-right-side) 
                     (push (make-grammar-rule 
                             :head hv :index 10001 :right-sides (list (list (second ai) (list '* (second ai))))
                           ) 
                           gr-rules
                     )
                  )  
                  (list-with-trenner 
                    (setq hv (make-grammar-sym ai act-head 0) hv1 (make-grammar-sym ai act-head 1))  
                    (push hv act-right-side) 
                    (unless (second ai) (error "There is a trenner-list seperating end-of-file-tokens !!!"))
                    (push (make-grammar-rule :head hv :index 10001 :right-sides (list (list (second ai) hv1)))
                          gr-rules
                    )  
                    (push (make-grammar-rule :head hv1 :index 10000 :right-sides (list nil)) gr-rules) 
                    (if (third ai)   
                      (push (make-grammar-rule :head hv1 :index 10001 :right-sides (list (list (third ai) (second ai) hv1)))
                            gr-rules
                      ) 
                      (warn "nil isn't a perfectly good seperator in a trenner list. Trenner-list ~a replaced by single ~a" 
                        (grammar-sym-name ai act-head 1)  (grammar-sym-name (second ai) act-head)
                      ) 
                    )
                  ) 
                  (? (setq hv (make-grammar-sym ai act-head))
                     (push hv act-right-side) 
                     (push (make-grammar-rule :head hv :index 10000 :right-sides (list nil)) gr-rules)    
                     (if (second ai)
                       (push (make-grammar-rule :head hv :index 10002 :right-sides (list (list (second ai)))) gr-rules)  
                       (warn "(? nil) replaced by empty token") 
                     )
                  ) 
                  (and (setq hv (make-grammar-sym ai act-head))
                       (push hv act-right-side) 
                       (push (make-grammar-rule :head hv :index 10000 :right-sides (list (cdr ai))) gr-rules)
                  ) 
                  ; statt and evtl. terminal 
                  (new-token (setq hv (make-grammar-sym ai act-head))
                             (push (make-grammar-rule :head hv :index 10003 :right-sides (list (cdr ai))) gr-rules)
                  )   
                  ; inserted 8.4.1991
                  (t (error "unknown grammar expression ~a" ai))    
                  ; inserted 8.4.1991
                )
                (push ai act-before) 
              ) 
        ) 
  ) 
)   
; new version 8.4.1991

#-kcl
(defconstant +sys-fn-tab  
             ; changed name 7.5.1991 (war fn-tab)
  `((10000 . ,#'(lambda (token-st) (declare (ignore token-st)) nil)) 
    (10001 . ,#'(lambda (token-st) (cons (t-val 2) (t-val 1))))
    (10002 . ,#'(lambda (token-st) (t-val 1))) 
    (10003 . ,#'(lambda (token-st &aux erg) 
                  (dotimes (ai (length token-st) (nreverse erg)) 
                    (push (t-val (1+ ai)) erg)
                  )
                )
    ) 
    ; inserted 8.4.1991
   )
)
; #-kcl inserted 24.8.92 

#+kcl
(defun sys-fn-tab-0 (token-st) (declare (ignore token-st)) nil)
; inserted 24.8.92

#+kcl
(defun sys-fn-tab-1 (token-st) (cons (t-val 2) (t-val 1)))
; inserted 24.8.92

#+kcl
(defun sys-fn-tab-2 (token-st) (t-val 1))
; inserted 24.8.92

#+kcl
(defun sys-fn-tab-3 (token-st &aux erg) 
  (dotimes (ai (length token-st) (nreverse erg)) 
    (push (t-val (1+ ai)) erg)
  )
)
; inserted 24.8.92

#+kcl
(defconstant +sys-fn-tab  
   `((10000 . ,#'sys-fn-tab-0)
     (10001 . ,#'sys-fn-tab-1)
     (10002 . ,#'sys-fn-tab-2)
     (10003 . ,#'sys-fn-tab-3)
    )
)
; changed name 7.5.1991 fn-tab -> +sys-fn-tab
; inserted 24.8.92

(defun merge-grammar-rules (gr-rules &aux erg act-rule act-head assoc-rule)
  (loop (unless gr-rules (return erg))
        (setq act-rule (pop gr-rules))
        (setq act-head (grammar-rule-head act-rule))  
        (loop
          (if (setq assoc-rule (assoc act-head gr-rules))  
            (progn (setf (cdr act-rule) (append (cdr assoc-rule) (cdr act-rule)))  
                   (setq gr-rules (remove assoc-rule gr-rules))
            )
            (return)
          )
        ) 
        (push act-rule erg)
  )
)
; Vorsicht !! : destruktiv & beachtet Selektoren nicht   

(defun sort-gr-rules-right-sides (gr-rules) 
  (mapcar #'(lambda (ai)
              (make-grammar-rule 
                :head (grammar-rule-head ai)
                :right-sides (sort (grammar-rule-right-sides ai) #'(lambda (ai aj) (< (length ai) (length aj))))
              ) 
            )
          gr-rules
  ) 
) 

(defun remove-duplicate-rules (gr-rules start-sym &aux lauf-rules act-rule act-head double-rule double-rule-head)  
  (setq lauf-rules gr-rules)
  (loop (unless lauf-rules (return gr-rules))
        (setq act-rule (pop lauf-rules)) 
        (setq act-head (grammar-rule-head act-rule))  
        (setq double-rule (car (member (grammar-rule-right-sides act-rule) lauf-rules :key #'grammar-rule-right-sides :test #'equal)))
        (when double-rule 
          (setq double-rule-head (grammar-rule-head double-rule)) 
          (when (eq double-rule-head start-sym)
            (psetq act-head double-rule-head
                   double-rule-head act-head 
                   double-rule act-rule
                   act-rule double-rule
            ) 
          )  
          (setq gr-rules
            (mapcar #'(lambda (ai)
                        (make-grammar-rule :head (grammar-rule-head ai)
                                           :right-sides (mapcar #'(lambda (aj)
                                                                    (mapcar #'(lambda (ak)
                                                                                (if (eq ak double-rule-head) act-head ak)
                                                                              ) 
                                                                            aj
                                                                    ) 
                                                                  ) 
                                                                (grammar-rule-right-sides ai)
                                                        )  
                        ) 
                      ) 
                    (remove double-rule gr-rules)
            ) 
          )
          (setq lauf-rules gr-rules) 
        )
        ; (pprint lauf-rules)  (terpri)
  )
)                            
; arglist changed 6.4.1991
; unbedingt vorher merge-grammar-rules aufrufen !! 
; ansonsten sind die Ergebnisse inkorrekt 

(defun transform-grammar (read-grammar start-sym)
  (remove-duplicate-rules 
    (sort-gr-rules-right-sides 
      (merge-grammar-rules
        (rule-transer
          (singlify-right-sides read-grammar)
        )
      )
    ) 
    start-sym
  )
)  

; improve-grammar moved to fast-p-grammar-support

(defun ttransform-grammar (ln start-sym)   
  (format t "There are ~a rules~%" (length ln))
  (act1 "making rules with one single right side..." "done~%" singlify-right-sides) 
  (format t "Now there are ~a rules~%" (length ln))
  (act1 "transforming all special expressions..." "done~%" rule-transer) 
  (format t "After expansion: ~a rules~%" (length ln))
  (act1 "merging rules with the same head..." "done~%" merge-grammar-rules) 
  (format t "After the merging: ~a rules~%" (length ln))
  (act1 "sorting the right-sides..." "done~%" sort-gr-rules-right-sides) 
  (act1 "trying to improve the grammar..." "done~%" remove-duplicate-rules start-sym)
  (format t "After improvement: ~a rules~%" (length ln))
  ln
)   
; new 6.4.1991
; moved here from fast-p-test 15.7.92

