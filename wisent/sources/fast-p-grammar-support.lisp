(in-package 'fast-parser)

#-clisp(require "scpa-general-tools")
; moved here 21.8.92

#-clisp(require "fast-p-grammar")

#-clisp(require "grammar-trans")

#-clisp(require "grammar-keyword-functions")

(provide "fast-p-grammar-support")

(provide "vector-fn-tab")
; inserted 21.8.92 from for-vector-fn-tab

; In dieser Datei finden sich jetzt u.a. die Konvertierungsfunktionen f"ur die fn-tab 

(export '(improve-grammar compile-grammar semantic-action compiled-semantic-action 
          token-eval-action compiled-token-eval-action token token-st
          default-keyword-translation 
          substitute-token-type simple-semantic-action compiled-simple-semantic-action
          ; inserted 15.5.1991 ; inserted 15.7.92
           action-next-sym action-on-stack action-actions get-shift-action
          ; inserted 15.7.92 
          get-reduce-action   default-keyword-trans  convert-grammar-fn-tab
         ); inserted 15.7.92  ; inserted 12.8.92     ; inserted 21.8.92 from for-vector-fn-tab
)        ; evtl. auch andere
         ; reformatted 14.8.92
;(proclaim '(inline get-ext-op-tab get-token-fn-tab get-mark-fn-tab get-fn-tab
;                   get-scanner get-semantic-error-tab
;           )
;)
; inserted 23.7.92

(defun get-start-sym (grammar)  
  (let ((hv (grammar-start-sym grammar)))
    (if (eq hv (grammar-start-sym (grammar-checked grammar))) hv
      (loop
        (if hv
          (if (symbolp hv) 
            (if (get-rle1-list hv (grammar-rle-base grammar))
                                   ; statt get-rle-base
              (return (setf (grammar-start-sym (grammar-checked grammar)) hv))
              (determine-a-start-sym
                (format nil
"There are no rules for your start-sym ~a in the rule-base of your grammar!
Do you want to choose a different start-sym?~%" hv
                )
                grammar
              )
            )
            (error "Incorrect grammar ! Your grammar start-sym ~s isn't a symbol" hv) 
          )
          (determine-a-start-sym
"You haven't got a grammar-start-sym. Do you want to determine one?~%" grammar
          )
        )
        (setq hv (grammar-start-sym grammar))
      )
    )
  )
)
; reformatted 13.8.92
; new version 14.7.92

(defun determine-a-start-sym (string grammar &aux hv)
  (if (y-or-n-p string)                      ; inserted 15.7.92
    (progn
      (loop 
        (format t "Your start-sym is: ")
        (when (setq hv (read)) (return))
        ; changed 15.7.92
        (format t "nil isn't a fairly good start-sym. Please choose a different one.~%")
      )
      (setf (grammar-start-sym grammar) hv)
    )
    (error "abort")
  )
)
; new 14.7.92

(defun get-fn-from-index (index fn-tab &optional (with-error t))
  "liefert die semantische Aktion zum Index index in der Fn-tab fn-tab"
  (let ((hv (or (get-from-index index fn-tab) (cdr (assoc index +sys-fn-tab)))))
    (if hv hv                                 ; corrected 16.7.92
      (if with-error (error "Sorry, no function for index ~s in fn-tab" index) nil)
    )
  )
)
; new version moved here from for-vector-fn-tab replacing A21.8.92
; new version 14.7.92

(defun get-rle-base (grammar &aux reachable-sym-tab)  
  (let ((rle-base (grammar-rle-base grammar)))
    (unless rle-base (error "Can't find any rules in your grammar. Maybe you already compiled it."))
    (if (eq rle-base (grammar-rle-base (grammar-checked grammar))) rle-base
      (progn
        ; (unless rle-base (warn "There are no rules in your grammar"))
        (get-terminals grammar t)
        (setq reachable-sym-tab (reachable-non-terminals (get-start-sym grammar) grammar))
        ; testet die Regeln ob jede nur Terminale und Nichtterminale enth"alt
        (dolist (ai rle-base)
          (if (inhash (car ai) reachable-sym-tab) 
            (progn
              (unless (symbolp (car ai)) 
                (error "The head ~a of an intern rule in the rule base a isn't a symbol" (car ai))
              )
              (dolist (aj (cdr ai))   
                (when (and (integerp (car aj))
                           (not (get-fn-from-index (car aj) (get-fn-tab grammar) nil))
                      )
                  (warn "There is no semantic-action for index ~s in the semantic-action-tab!" (car aj))
                )
              )  
            )
            (progn
              (warn "Nonterminal ~a isn't reachable from your start-sym. Deleting corresponding rule!" (car ai)) 
              (setf (grammar-rle-base grammar) (delete ai (grammar-rle-base grammar)))
            )  
          )
        ) 
        (setf (grammar-rle-base (grammar-checked grammar)) rle-base)
      ) 
    ) 
  )
)
; new version 15.8.92
; moved here from fast-p-grammar-support-patch1 replacing A21.8.92
; new version 13.8.92
; new version 8.4.1991

(defun reachable-non-terminals (sym grammar &optional (erg-tab (make-hash-table)) &aux hv)  
  (loop ; Pseudo-Loop     
    (when (terminal? sym (grammar-terminals grammar)) (return erg-tab))
    (if (setq hv (get-rle1-list sym (grammar-rle-base grammar)))
      (setf (gethash sym erg-tab) hv)
      (if (symbolp sym)
        (if (y-or-n-p
              (format nil "There are no rules for sym ~a. Do you want to add this sym to the terminals-set?" sym)
            )
          (progn (push sym (grammar-terminals grammar)) (return nil))
          (error "abort")
        )
        (error
"The element ~a on the right side of an intern rule is neither a correct terminal
nor a nonterminal with a definition rule" 
        )
      ) 
    )
    (dolist (ai hv)
      (dolist (aj (if (integerp (car ai)) (cdr ai) ai))
        (unless (inhash aj erg-tab)
          (reachable-non-terminals aj grammar erg-tab)
        ) 
      ) 
    ) 
    (return erg-tab)
  )
)
; new version 15.8.92
; moved here from fast-p-grammar-support-patch1 replacing A21.8.92
; name changed: reachable-syms -> reachable-non-terminals
; new version 13.8.92 
; new 8.4.1991

(defun confirm-merged (grammar &aux (rle-base (grammar-rle-base grammar)) hv) 
  (loop (unless rle-base (return t))
        (setq hv (pop rle-base))
        (when (assoc (car hv) rle-base)
              ; besser (get-rle1-list (car hv) rle-base) ; remark 14.7.92
          (format t "Your grammar-rules are not merged !~%Starting remerging...")
          (setf (grammar-rle-base grammar)
            (merge-grammar-rules (grammar-rle-base grammar))
          )
          ; reformatted 14.8.92
          (format t "done~%") (return t)
        ) 
  ) 
) 
; new 8.4.1991 
; assoc-remark 
; wird aktuell nicht benutzt

(defun get-terminals (grammar &optional (intern nil))
  (let ((hv (grammar-terminals grammar)) hv1)
   (if (and (eq hv (grammar-terminals (grammar-checked grammar)))
            (eq (grammar-keywords grammar)
                (grammar-keywords (grammar-checked grammar))
            )
            (not intern)
            (eq (grammar-rle-base grammar) (grammar-rle-base (grammar-checked grammar)))
       )
    hv
    (prog (rle-base)
      (if intern
        (setq rle-base (grammar-rle-base grammar))
        (progn
          (setq rle-base (get-rle-base grammar))
          (when (eq (grammar-terminals grammar)
                    (grammar-terminals (grammar-checked grammar))
                )
            (return (grammar-terminals grammar))
          )
        )
      )
      (setq hv (grammar-terminals grammar))         
      (if (and (not hv)
               (or (grammar-keywords grammar)  
                   (y-or-n-p "You've got an empty list of terminals. Shall I calculate such a list?")
               )
          )
       (progn 
        (dolist (ai rle-base)
         (dolist (aj (cdr ai))   
           (dolist (ak (if (integerp (car aj)) (cdr aj) aj))
             (unless (terminal? ak (grammar-terminals grammar)) 
               (unless (get-rle1-list ak rle-base)  
                 (if (symbolp ak)
                   (push ak (grammar-terminals grammar))
                   (error "Found ~a. It's neither a terminal nor a nonterminal, not even a symbol" ak ) 
                 )
               )
             )  
           ) 
         ) 
        )
        (push nil (grammar-terminals grammar))
        (when (setq hv1 (set-difference (get-grammar-keywords grammar)
                                         ; changed 14.8.92 war get-keywords
                                        (grammar-terminals grammar)
                        )
              )
          (warn "The following keywords are not known as terminals: ~a~%" hv1)
        )
       )
       (progn (get-grammar-keywords grammar)
               ; changed 14.8.92 war get-keywords
        (dolist (ai hv)
         (when (get-rle1-list ai rle-base)
           (when (y-or-n-p       ; changed 13.8.92 war (grammar-rle-base grammar)
                   (format nil "Found rules for 'terminal' ~a in the grammar-rule-base. Do you want to abort?" ai)
                 )  
             (error "abort")
           ) 
           (format t "I will delete ~a from the set of terminals.~%" ai)
                                                                     ; corrected 16.8.92
           (setf (grammar-terminals grammar) (delete ai (grammar-terminals grammar)))
         ) 
        )
       )
      )
      (setf (grammar-terminals (grammar-checked grammar)) (grammar-terminals grammar))
    ) 
   )
  )
)
; new version 14.8.92 moved here from keyword-patch 21.8.92 replacing A21.8.92
; new version 13.8.92 
; changed 6.4.1991

(defun get-ext-op-tab (grammar)
  (grammar-ext-op-tab grammar)
  ; may be some checks would be in order here
)  

(defun get-token-fn-tab (grammar)
  (grammar-token-fn-tab grammar)   
) 

(defun get-mark-fn-tab (grammar)
  (grammar-mark-fn-tab grammar)   
)  

(defun get-fn-tab (grammar)
  (grammar-fn-tab grammar)   
)  

(defun get-scanner (grammar)
  (grammar-scanner grammar)   
) 

(defun get-ignore-val (grammar)
  (let ((hv (grammar-ignore-val grammar)))
    (unless (symbolp hv)
      (error "The ignore-val should be a symbol instead of ~a" hv)
    )  
    hv
  ) 
)    

(defun get-semantic-error-tab (grammar)
  (grammar-semantic-error-tab grammar)
) 
; new 6.4.1991  

;(defun get-keywords (grammar) 
;  (let ((hv (grammar-keywords grammar))) 
;    (if (eq hv (grammar-keywords (grammar-checked grammar))) hv 
;      (progn (dolist (ai hv)
;               (unless (symbolp ai) (error "keyword ~a isn't a symbol" ai))
;             ) 
;             (unless (subsetp hv (grammar-terminals grammar)) 
;               (format t "Adding missing keywords to terminals.~%")
;               (setf (grammar-terminals grammar)
;                 (union hv (grammar-terminals grammar))
;               )
;               ; reformatted 14.8.92
;             ) 
;             (setf (grammar-keywords (grammar-checked grammar)) hv)
;      )
;    )
;  )
;)  
; new 8.4.1991 

;(defun get-keyword-trans-tab (grammar)
;  (let ((hv (grammar-keyword-trans-tab grammar))) 
;    (if (eq hv (grammar-keyword-trans-tab (grammar-checked grammar))) hv 
;      (let ((keywords (get-keywords grammar)))
;        (dolist (ai hv)  
;          (unless (symbolp (car ai)) 
;            (error "left-side ~a of keyword-trans-tab-record ~a isn't a symbol"
;                   (car ai) ai
;            )
;            ; reformatted 14.8.92 
;          )   
;          (unless (member (cdr ai) keywords)
;            (if (y-or-no-p (format nil "~a isn't a keyword yet. Add as keyword?")) 
;              (if (symbolp (cdr ai)) 
;                (progn (push (cdr ai) (grammar-keywords grammar)) 
;                       (setq keywords (get-keywords grammar))
;                ) 
;                (error "Sorry, can't add: ~a isn't a symbol" (cdr ai))
;              ) 
;              (error "abort")
;            ) 
;          ) 
;        )  
;        (setf (grammar-keyword-trans-tab (grammar-checked grammar)) hv)
;      )
;    )
;  )
;)
; new 8.4.1991   

(defun improve-grammar (grammar &key (force-improve nil))
  (if (or force-improve (not (grammar-improved grammar)))
    (let* ((rle-base (get-rle-base grammar)) (length (length rle-base)))  
     (setf (grammar-rle-base grammar) 
       (remove-duplicate-rules
         (sort-gr-rules-right-sides rle-base)
         (get-start-sym grammar)
       )
     ) ; reformatted 14.8.92
     (when (< (length (grammar-rle-base grammar)) length) 
       (format t "Could improve your grammar !~%")
     ) 
     (setf (grammar-improved grammar) t)
    ) 
    (format t "Your grammar seems to be improved.~%")
  )
)  
; new 6.4.1991  
; moved here from fast-p-grammar-trans 10.4.1991  

(defvar *default-grammar) 
; moved here 10.4.1991 from fast-p
; inserted there 5.4.1991

(defun converted-fn-tab (fn-tab &aux (max 0) (anz 0) (erg nil) )
                                                              ; corrected 16.7.92
  "konvertiert eine fn-tab in einen Vektor oder eine Hashtabelle"
  (typecase fn-tab
    (list 
      (dolist (ai fn-tab)
        (incf anz)
        (unless (and (integerp (car ai)) (>= (car ai) 0))
                      ; changed 15.7.92 war numberp
          (error "incorrect entry ~a in fn-tab" ai)
        )
        (when (> (car ai) max) (setq max (car ai)))
      )
      (if (< (/ anz (1+ max)) 0.8)
        (progn 
          (setq erg (make-hash-table))
          (dolist (ai fn-tab erg)
            (setf (gethash (car ai) erg) (cdr ai))
          )
        )
        (progn
          (setq erg (make-array (list (1+ max)) :initial-element nil))
                                                ; inserted 16.8.92 wegen cmu
          ; initial-contents nil wird vorausgesetzt
          ; war in cmu aber nicht so :-)
          (dolist (ai fn-tab erg)
            (setf (svref erg (car ai)) (cdr ai))
          )
        )
        ; corrected 24.7.92
      )
    )
    ((or vector hash-table) fn-tab)
    (t (error "fn-tab has wrong format"))
  )   
)
; new 14.7.92
; moved here from for-vector-fn-tab 21.8.92

(defun convert-grammar-fn-tab (&optional (grammar *default-grammar))
  "konvertiert die fn-tab einer Grammatik in einen Vektor oder eine Hashtabelle"
  (setf (grammar-fn-tab grammar) (converted-fn-tab (get-fn-tab grammar)))
)
; new 14.7.92
; moved here from for-vector-fn-tab 21.8.92

; compile-object moved to general-tools 15.7.92
; compile-in-place moved to general-tools 15.7.92

(defun compile-grammar (&optional (grammar *default-grammar) 
                        &key (precompile nil) (local nil) (optimize-only nil)
                        &aux hv
                       )
  "compiliert eine Grammatik oder/und optimiert ihre internen Datenstrukturen"
  (unless precompile
    (get-parse-tab grammar) 
    (setf (grammar-rle-base grammar) nil)
    (setf (grammar-rle-base (grammar-checked grammar)) nil)
  )
  (setf (grammar-fn-tab grammar) (converted-fn-tab (get-fn-tab grammar)))
  (unless optimize-only  
    (dolist (ai (get-token-fn-tab grammar)) (compile-in-place (cdr ai) local)) 
    (dolist (ai (get-mark-fn-tab grammar))
      (dolist (aj (cdr ai)) (compile-in-place (cdr aj) local))
    )
    (typecase (grammar-fn-tab grammar)
      (vector (dotimes (ai (length (grammar-fn-tab grammar)))
                (when (setq hv (svref (grammar-fn-tab grammar) ai))
                  (compile-to-place (svref (grammar-fn-tab grammar) ai) hv local)
                )
              )
      )
      (hash-table (maphash
                    #'(lambda (key val)
                        (compile-to-place (gethash key (grammar-fn-tab grammar)) val local)
                      )
                    (grammar-fn-tab grammar)
                  )
      )
      ;(list (dolist (ai (get-fn-tab grammar)) (compile-in-place (cdr ai) local)))
      (t (error "fn-tab has wrong format"))
    )
    (compile-in-place (grammar-scanner grammar) local)
  )
)
; new version 15.8.92 moved here from for-vector-fn-tab replacing A21.8.92
; new version 8. & 14. & 15.7.92
; 16.7.92 jeweils local eingef"ugt

(defmacro calc-token-type-expr () 
  ";;i"
  '(progn 
     (when (and character-terminals (= (length (token-string token)) 1))
       (setq hv (char (token-string token) 0))
     ) 
     (if (token-type token)
       (cons hv
             (if subst
               (if (listp (token-type token))
                 (substitute default subst (token-type token))
                 (list (if (eq (token-type token) subst) default (token-type token)))
               )
               (if (listp (token-type token))
                 (token-type token) (list (token-type token))
               )
               ; corrected 14.8.92 war (token-type token)
             )
       )
       hv
     ) 
   )
)
; new 9.4.1991
; new version 12.8.92

; Definitionserleichternde Makros

(defmacro default-keyword-trans
   (token keywords
    &key (keyword-trans-tab nil) (default nil) (subst nil)
         (package *package*) (all-upper t) (character-terminals nil)
         (string-mode nil)
   )
  `(default-keyword-translation ,token ,keywords ,keyword-trans-tab ,default ,subst
     :package ,package :all-upper ,all-upper :character-terminals ,character-terminals
     :string-mode ,string-mode
   )
)
; reformatted 14.8.92
; new 12.8.92

(defun default-keyword-translation
   (token keywords &optional keyword-trans-tab default subst 
                   &key (package *package*) (all-upper t) (character-terminals nil)
                        (string-mode nil)
   )
   ; reformatted 14.8.92
  (let* ((search-string
           (if all-upper (string-upcase (token-string token)) (token-string token))
         )
         ; reformatted 14.8.92
         (search-atom (intern search-string package)) (hv nil)
        )
    (setf (token-type token) 
      (if (setq hv
            (if string-mode
              (find search-string keywords :test #'string= :key #'symbol-name)
              (find search-atom keywords)
            )
          )
        (calc-token-type-expr)
        (let ((hv1 (if string-mode
                     (assoc search-string keyword-trans-tab :test #'string= :key #'symbol-name)
                     (assoc search-atom keyword-trans-tab)
                   )
              )
             )  
          (if hv1
            (progn (setq hv (cdr hv1)) (calc-token-type-expr))
            (if (token-type token)
              (if subst
                (if (listp (token-type token))
                  (substitute default subst (token-type token))
                  (if (eq (token-type token) subst) default (token-type token))
                )
                (if default
                  (if (listp (token-type token))
                    (cons default (token-type token))
                    (list default (token-type token))
                  )
                  (token-type token)
                )
              ) 
              default
            ) 
          )
        ) 
      )
    )
    (setf (token-val token) (or hv search-atom))  
  )
)
; new version 12.8.92
; new version 9.4.1991 
; new 8.4.1991

(defmacro substitute-token-type (token new-type old-type)
  (let ((intern-token (gensym)))
  `(let ((,intern-token ,token))
   ; inserted 17.5.1991
     (setf (token-type ,intern-token) 
       (calc-token-type-substitution ,intern-token ,new-type ,old-type)
     )
   )
   ; inserted 17.5.1991
  )
)
; new 15.5.1991
   
(defun calc-token-type-substitution (token new-type old-type)
  (if (listp (token-type token))
    (substitute new-type old-type (token-type token))
    (if (eq (token-type token) old-type) new-type
     (progn (warn "token ~a wasn't of type ~a. No substitution occured." token old-type)
            (token-type token)
     )
    )
  )
)
; new 15.5.1991

(defmacro simple-semantic-action (&body body) 
  `#'(lambda (token-st &optional environment)
       (declare (ignore token-st)) 
       (values (progn ,@body) environment)
     )
)
; new version 31.7.92 moved here from environ-patch replacing A21.8.92
; new 13.7.92

(defmacro semantic-action (&body body)
  `#'(lambda (token-st &optional environment)
       (values (progn ,@body) environment)
     ) 
)
; new version 31.7.92 moved here from environ-patch replacing A21.8.92

(defmacro complex-semantic-action (&body body)
  `#'(lambda (token-st &optional environment) ,@body)
)
; new 31.7.92 moved here from environ-patch

(defmacro token-eval-action (&body body) 
  `#'(lambda (token) ,@body)
)  

(defmacro compiled-simple-semantic-action (&body body)
  (compile nil 
    `(lambda (token-st &optional environment)
       (declare (ignore token-st)) 
       (values (progn ,@body) environment)
     )
  )
)
; new version 31.7.92 moved here from environ-patch replacing A21.8.92
; new 13.7.92

(defmacro compiled-semantic-action (&body body)
  (compile nil 
    `(lambda (token-st &optional environment)
       (values (progn ,@body) environment)
     )
  )
)
; new version 31.7.92 moved here from environ-patch replacing A21.8.92
; new version 8. & 13.7.92
; Bsp. :
; (setf (grammar-rle-base *my-grammar) 
;   `( (a . ,(compiled-semantic-action (cons (t-val 1) (t-val 2))))
;    ) 
; )

(defmacro compiled-complex-semantic-action (&body body)
  (compile nil `(lambda (token-st &otional environment) ,@body))
)
; new 31.7.92 moved here from environ-patch
    
(defmacro compiled-token-eval-action (&rest body)
  (compile nil `(lambda (token) ,@body))
)
; new version 8 & 13.7.92

(defmacro action-next-sym (action)
  `(first ,action)
)
; new 14.7.92

(defun dynamic-action? (action &optional (with-error nil))
  (or (and (listp action) (= (length action) 3) (listp (third action)))
      (if with-error (error "~a is'nt a dynamic action" action) nil)
  )
)
; new 14.7.92
      
(defmacro action-on-stack (action)
  (let ((hv (gensym)))
    `(let ((,hv ,action))
       (dynamic-action? ,hv t)
       (second ,hv) 
     )
  )
)
; new 14.7.92

(defmacro action-actions (action)
  (let ((hv (gensym)))
    `(let ((,hv ,action))
       (dynamic-action? ,hv t)
       (third ,hv) 
     )
  )
)
; new 14.7.92

(defun get-shift-action (action)
  (dynamic-action? action t)
  (if (= (length (first (third action))) 2)
    (first (third action))
    (error "dynamic action ~a has no shift action" action)
  )
)
; new 14.7.92

(defun get-reduce-action (name action &optional index)
  (dynamic-action? action t)
  (let ((hv (find name (third action) :key #'second)))
    (if hv
      (if (or (not index) (= (fourth hv) index))  hv
        (error "get-reduce-action>> could not find reduce-action named ~a
with semantic-index ~a in dynamic action ~a." name index action
        )
      )
      (error "get-reduce-action>> could not find reduce-action named ~a
in dynamic action ~a." name action
      )
    )
  )
)
; new 14. & 15.7.92

(defun check-parse-tab (parse-tab mark-fn-tab &optional (no-mark-check nil))
  "check a parse-tab-object"                  ; inserted 12.8.92
 (if parse-tab
   (if (vectorp parse-tab)
     (unless no-mark-check 
      (dotimes (ai (length parse-tab))
       (dolist (aj (svref parse-tab ai))
         (when (and (= (length aj) 3)
                    (not (get-fn-from-mark-type (second aj) (first aj) mark-fn-tab nil))
               )
           (warn "There is no conflict resolution-function for a conflict in state ~a with ~a on stack; next sym ~a"
             ai (second aj) (first aj)
           )
         )
       )
      )
     )
     ; unless frame inserted 12.8.92
     (warn "Parse-tab is of wrong type.")
           ; changed 12.8.92 war "Parse-tab is of wrong type. No output."
   )
   (warn "There is no parse-tab yet in your grammar.")
 )
)
; new 14. & 15.7.92

(defun get-parse-tab (grammar &optional (no-mark-check nil))
                              ; inserted 12.8.92
  (let ((hv (grammar-parse-tab grammar)) (hv1 (grammar-mark-fn-tab grammar)))   
    (unless hv 
      (format t "You haven't got a parse-tab for your grammar yet. I will try to calculate one.~%")  
      (setq hv (setf (grammar-parse-tab grammar) (pgen1 :grammar grammar)))
    )
    (unless (and (eq hv  (grammar-parse-tab (grammar-checked grammar)))
                 (eq hv1 (grammar-mark-fn-tab (grammar-checked grammar)))
            )
      (check-parse-tab hv hv1 no-mark-check)
                              ; inserted 12.8.92
      ; evtl. Ergebnis mit ber"ucksichtigen
      (setf (grammar-parse-tab (grammar-checked grammar)) hv)
      (unless no-mark-check (setf (grammar-mark-fn-tab (grammar-checked grammar)) hv1))
      ; changed 12.8.92 war (setf (grammar-mark-fn-tab (grammar-checked grammar)) hv1)
    )
    hv
  )
)
; new version 14. & 15.7.92
     

