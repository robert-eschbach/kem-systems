(in-package 'fast-parser) 

(provide 'fast-parser-runtime-support)

#-clisp(require "scpa-general-tools")
; inserted 15.7.92  

#-clisp(require "fast-p-grammar")  
; inserted 5.4.1991  

#-clisp(require "fast-p")
; inserted 10.4.1991 (wegen get-parse-tab)

#-clisp(require 'gii)

(use-package 'gii)

(export '(fast-parse *semantic-error       token-st             parse-error           *semantic-warning))  
                     ; inserted 5.4.1991   ; inserted 5.4.1991  ; inserted 10.4.1991  ; inserted 30.7.92
                     ; changed 6.4.1991   
         ; moved  token token-p token-type token-string  oken-val make-token copy-token t-val
         ; to fast-p-grammar 10.4.1991

;(import '(scanner-generator:c-get-next-token)) 
; changed to comment 8.4.1991 
; inserted 28.3.1991

(defmacro init-parse-state ()  
  ";;i in fast-parse" 
  '(setq state-stack (list 0) token-stack nil)
)  
; stark gegenueber dem Original geaendert

(defun get-next-primitive-token (inp-state &optional ignore-chars &aux char str) ; scan+parse  
  (loop   
    (unless (input-left1 inp-state)
      (return (values (make-token :type nil :string "") inp-state)) 
    )                                   ; fuer eof
    (setq char (input-pop1 inp-state)) 
    (setq str (get-input-act-str inp-state))
    (unless (member char ignore-chars)  
      (return 
        (values (make-token :type char :string str :val char)
                inp-state
        )  
      )
    )
  )
)  

; token defstruct moved to fast-p-grammar 10.4.1991

(defun acceptable-token-type (token-type actions-record)
  (if (consp token-type)
       ; changed 11.8.92 war listp
    (some #'(lambda (ai) (assoc ai actions-record)) token-type)
    (assoc token-type actions-record)
  )
)
; new 25.7.92
; moved here from val-token-patch & scpa-run 21.8.92

(defun valuate-token (token token-fn-tab &optional ambigious-token-info actions-record &aux hv)    
  (if (consp (token-type token))
    (if (setq hv (cdr (assoc (token-type token) token-fn-tab :test #'equal)))
      (setf (token-val token) (funcall hv token))
      ; genau auf den mehrdeutigen Token ausgerichtete Evaluierungsprozeduren werden in jedem Fall genommen
      (let (token-kopie token-type no-preserve)
        (if (dolist (ai (token-type token) (progn (setq token-kopie token) nil))
              (if (setq hv (cdr (assoc ai token-fn-tab)))
                (progn
                  (setq token-kopie (copy-token token))
                  (setf (token-val token-kopie) (funcall hv token-kopie))
                  (when (acceptable-token-type (token-type token-kopie) actions-record)
                    (setq token-type ai) (return t)
                  )
                )
                (when (assoc ai actions-record)
                  (setq token-type ai token-kopie token) (return t)
                )
              )
            )
          (when ambigious-token-info 
            (format t "treating ambigious token ~a as token of type ~a.~% result-token is ~a.~%" 
                      token token-type token-kopie
            )
          )
          (when (setq no-preserve
                    (mapcan #'(lambda (ai) (if (acceptable-token-type ai actions-record) (list ai) nil))
                            (token-type token)
                    )
                  )  
            (warn "The token-fns for the token-types ~a did not preserve these potentially acceptable token-types.
This leads to a parse-error." no-preserve
            )
          )
        )
        (return-from valuate-token token-kopie)
      )
    )
    (when (setq hv (cdr (assoc (token-type token) token-fn-tab)))
      (setf (token-val token) (funcall hv token))
    )
  )
  token
)
; new version 21.8.92 moved here from val-token-patch replacing A21.8.92
; new version 17.5.1991 
; stark gegenueber dem Original geaendert
; was man evtl. "andern k"onnte: da"s in jedem entsprechenden Fall eine preserve-warning ausgegeben wird
; aber: Zeitbedarf!

(defun print-token (token trace-mode)       ; scan+parse  
  (if (and trace-mode (not (or (eq trace-mode 4) (eq trace-mode 5)))) (format t "~s~%" token))
)                          ; changed 8.5.1991
; kleinere Abweichungen vom Original   
; vorlaeufige Version 

(defun print-parse-state (trace-mode state-stack token-stack) 
  (when (and (consp trace-mode) (integerp (cdr trace-mode)))
                                 ; changed 15.7.92 war numberp
    (when (> (length token-stack) (cdr trace-mode))
      (setq token-stack 
        (subseq token-stack 0 (cdr trace-mode))
        ; changed 12.8.92
        ; was (subseq token-stack 0 (min (length token-stack) (cdr trace-mode)))  
        ; changed 8.5.1991 
        ; was (reverse (subseq (reverse token-stack) (- (length token-stack) (cdr trace-mode)) (length token-stack)))
      )   
      (format t "...")
    )   
    (setq trace-mode (car trace-mode))
  ) 
  ; inserted 9.4.1991 ; please make better version later
  (case trace-mode 
    ((2 3 5)  (format t "~s~%" (reverse state-stack))) 
          ; inserted 8.5.1991
  )  
  (case trace-mode    
    (3 (format t "~s~%" (reverse token-stack)))
    ((4 5) (format t "~s ~s~%" (mapcar #'token-type (reverse token-stack)) (car token-stack)))  
     ; changed 8.5.1991
    (t (format t "~s~%" (mapcar #'token-type (reverse token-stack))))
  ) 
)  
; stark gegenueber dem Original geaendert  

(defun print-spys (spy-mode state-stack token-stack hv)
  (setq hv (car hv)) 
  (when (or (symbolp hv) 
            (and (consp hv) (funcall (cdr hv) (car token-stack)))
        ) 
    (when spy-mode (print-parse-state spy-mode state-stack token-stack)) 
    (terpri)
    (pprint (car token-stack)) 
    (terpri)
  ) 
) 
; new 8.5.1991

(defun get-fn-from-mark-type (mark-type act-sym mark-fn-tab &optional (with-error t))
  (let* ((hv (cdr (assoc mark-type mark-fn-tab :test #'equal)))
         (hv1 (or (cdr (assoc act-sym hv)) (cdr (assoc t hv))))
        )          
    (if hv1 hv1 
      (if with-error 
        (error "no mark-resolution-function-for mark-type ~s next sym ~s" mark-type act-sym)
        nil
      )
    )
  ) 
)
; new version 14.7.92
                    
; get-fn-from-index  moved to fast-p-grammar 10.4.1991
; t-val  moved to fast-p-grammar 10.4.1991

(defun cc-get-next-token (inp-state ignore-val scanner &aux lexical-overread (lexical-error nil))
  (loop                                                                      ; inserted 2.5.1991
    (unless (input-left1 inp-state)  
      (when lexical-overread (format t "not found~%"))
      (return (values (make-token :type nil :string "") inp-state lexical-error)) 
    )                                   ; fuer eof                ; inserted 2.5.1991
    (multiple-value-bind (term str inp reason)
      (funcall scanner inp-state) ; geht, da inp-state destruktiv veraendert wird  
      (if term   
        (progn 
          (when lexical-overread (format t "found~%") (setq lexical-overread nil))
          (unless (equal term ignore-val) 
            (return (values (make-token :type term :string str) inp lexical-error))
          )                                                         ; inserted 2.5.1991
        ) 
        (unless lexical-overread 
          (format t "lexical-error in line nr. ~a : ~a~% position ~a : ~a (read string was ~s)~%" 
             (input-act-line-nr inp-state) (input-act-line inp-state) 
             (1+ (- (input-act-pos inp-state) (input-act-line-start inp-state))) 
             reason str
          )    
          (format t "searching for next token...")
          (setq lexical-overread t lexical-error t)  
        )                          ; inserted 2.5.1991
      )
    )
  )
)  
; new version 8.4.1991

;---  

(defun primitive-fast-get-parse-action (token t-type actions-record)
  (let (hv)
    (if (consp t-type)
      (dolist (ai t-type)
        (when (setq hv (assoc ai actions-record))
          (setf (token-type token) ai)  
          (return hv)
        )
      )
      (assoc t-type actions-record)
    )
  )
)
; new 9.4.1991 

(defun fast-get-parse-action (state t-type parse-tab inp-state act-token overread &optional (suppress-eoi nil))
  "sucht nach parse-action zu state state und Symbol t-type"  
  (let ((hv1 (primitive-fast-get-parse-action act-token t-type (svref parse-tab state))))
    (if hv1 (values hv1 nil)
      (progn 
        (if overread
          (values nil t)
          (if t-type
            (progn 
              (format t "~&parse-error in line nr. ~a : ~a~% position ~a : one of ~a expected~% instead of ~a ~s~%" 
                (input-act-line-nr inp-state) (input-act-line inp-state) 
                (1+ (- (input-act-pos inp-state) (input-act-line-start inp-state)))
                (mapcar #'car (svref parse-tab state)) t-type (token-string act-token)
              )
              (values nil t)
            )
            (if suppress-eoi
              (values nil nil)
              (progn
                (format t "~&premature end of input after line nr. ~a : ~a~% one of ~a expected~%"
                             ; changed 20.8.92 war unexpected
                  (input-act-line-nr inp-state) (input-act-line inp-state) 
                  (mapcar #'car (svref parse-tab state))
                )
                (values nil t)
              )
            )
          )
        ) 
      ) 
    )
  )
)
; angepasste Version vom 19.8.92, die mit den on-line-parsern zsarbeiten kann
; aus on-line-parser.lisp
; new version 5.4.1991

(defun print-semantic-error-message (keyword inp-state semantic-error semantic-error-tab token-st)
                                     ; inserted 6.7.92
  "gibt Meldung bei einem semantischen Fehler oder einer semantischen Warning aus"
  ; comment changed 6.7.92 
 (let ((semantic-error-message (semantic-error-message keyword inp-state semantic-error semantic-error-tab token-st)))
  (when semantic-error-message                         ; inserted 6.7.92
   (format t "semantic-~a in line nr. ~a : ~a~% position ~a : ~a ~%" keyword
                       ; changed 6.7.92 war error                    ; inserted 6.7.92
    (input-act-line-nr inp-state) (input-act-line inp-state) 
    (1+ (- (input-act-pos inp-state) (input-act-line-start inp-state)))
    semantic-error-message
   ) 
  )
 )
)  
; new version 9.4.1991

(defun semantic-error-message (keyword inp-state semantic-error semantic-error-tab token-st)
 "berechnet die Meldung fuer einen semantischen Fehler oder eine semantische Warnung"
 ; docu-string changed 15.7.92
 (if (stringp semantic-error) semantic-error
   (let ((hv (cdr (assoc (ext-car semantic-error) semantic-error-tab))))
     (when (and (consp semantic-error) (stringp hv))
       (setq hv (apply #'format nil hv (cdr semantic-error)))
     )
     (when (and hv (not (stringp hv)))
       (when (or (not (or (symbolp hv) (numberp hv)))  (fboundp hv))
                                                       ; noch unbefriedigend
         (setq hv (funcall hv inp-state semantic-error token-st))
       )
       (when (and hv (not (stringp hv)))
                      ; corrected 16.7.92
         (setq hv (format nil "semantic ~a of type ~a" keyword semantic-error)) 
       )
     )
     hv
   )
 )
)    
; new version 6.7.92

; moved ext-car to general-tools 15.7.92

(defvar *semantic-error nil)  
; new 6.4.1991
; dient zur Meldung semantischer Fehler durch semantische Aktionen

(defvar *semantic-warning nil)  
; new 6.7.1992
; dient zur Meldung semantischer Warnings durch semantische Aktionen

(defun fast-parse (inp-object &key (grammar (opt-val *default-grammar (make-grammar))) 
                                   (parse-tab (get-parse-tab grammar)) 
                                   (start-sym (get-start-sym grammar))
                                   (ignore-val (get-ignore-val grammar))
                                   (trace-mode nil) (raw-mode nil) 
                                   (token-fn-tab (get-token-fn-tab grammar))
                                   (mark-fn-tab (get-mark-fn-tab grammar))
                                   (fn-tab (get-fn-tab grammar)) (scanner (get-scanner grammar))
                                   (semantic-error-tab (get-semantic-error-tab grammar))
                                   talk (token-info-step 200) token-info (spy nil) (spy-mode nil)
                                   (environment nil)
                                   ; +
                              &aux inp-state act-token old-token action parse-error 
                                   state-stack token-stack overread (token-count 0) dummy-t-type  
                                   (lexical-error nil) hv hv1 (stream-p-flag (streamp inp-object))
                  )                                       ; + ; on*
 "parst das Inputobjekt inp-object gemaess angegebenen parse-tab und start-sym"  
 (if (symbolp spy) 
   (setq spy (list spy)) 
   (unless (listp spy) (error "fast-parse>> spy should be a list, not ~s" spy))
 )   
 (unless spy-mode (setq spy-mode trace-mode))  
 (setq *semantic-error nil *semantic-warning nil) 
 (when (and raw-mode (eq ignore-val 'ignore))  (setq ignore-val nil))
 ; korrekt ?
 (init-parse-state) 
 (with-input-from (inp-state inp-object)
  (loop 
   (multiple-value-setq (act-token inp-state lexical-error)
     (if raw-mode
         (get-next-primitive-token inp-state ignore-val)
         (cc-get-next-token inp-state ignore-val scanner) 
     )                                          
   )    
   (when lexical-error (setq parse-error t)) 
   (setq act-token
     (valuate-token act-token token-fn-tab token-info (svref parse-tab (first state-stack))) 
   )
   (when talk 
     (incf token-count)
     (when (zerop (mod token-count token-info-step))
       (when parse-error (terpri)) (format t "~a..." token-count)
     )
   )
   (if trace-mode (print-token act-token trace-mode))
   (setq old-token nil)
   (prog ()
    ; changed 21.8.92 war loop
     inner-loop-begin
     ; inserted 21.8.92   
     (when (and (eq (token-type act-token) start-sym)
                old-token  
                ; inserted 6.4.1991 old-token = nil ergibt Fehler
                (eq (token-type old-token) nil)  ; nil steht fuer eof oder eoi
                (not (cdr state-stack)) 
                (eq (first state-stack) 0) (not token-stack)
           )    
       (push act-token token-stack)  
       (if trace-mode (print-parse-state trace-mode state-stack token-stack))
       (return-from fast-parse       
         (if parse-error 'parse-error 
           (if environment
             (values (token-val act-token) act-token environment)
             (values (token-val act-token) act-token)
           )
         ) ; +*
       )
     )  
     (when trace-mode (setq dummy-t-type (token-type act-token))) 
     (multiple-value-setq (action overread) 
       (fast-get-parse-action 
         (first state-stack) (token-type act-token) 
         parse-tab inp-state act-token overread stream-p-flag
       )                                        ;on*
     )     
     (when trace-mode 
       (unless (eq (token-type act-token) dummy-t-type)
         (format t "token-type changed: ") 
         (print-token act-token trace-mode)
       )
     )
     (unless action
       (if (and stream-p-flag (not (token-type act-token)))
         (if (or parse-error (not (peek-char nil inp-object nil nil)))
           (progn (fast-get-parse-action 
                    (first state-stack) (token-type act-token) 
                    parse-tab inp-state act-token overread nil
                  ) 
                  (return-from fast-parse 'parse-error)
           )
           (return)
         )
         (progn
           (unless (token-type act-token) (return-from fast-parse 'parse-error))
                   ; Bedeutung eof oder eoi erreicht
           (setq parse-error t)
           (return)
         )
       )
     )
     ; on* war:    
     ;(unless action
     ;  (unless (token-type act-token) (return-from fast-parse 'parse-error))
     ;          ; Bedeutung eof oder eoi erreicht
     ;  ; moved here 19.8.92
     ;  (setq parse-error t)
     ;  (return)
     ;)
     ;---          
     ;(when (= (length action) 3)  
     ;  (setq action 
     ;    (funcall (get-fn-from-mark-type (second action) (first action) mark-fn-tab) 
     ;      token-stack action act-token                                 
     ;    )
     ;  )
     ;)
     ; modified moved into case 21.8.92
     case-begin
     ; inserted 21.8.92
     (case (length action) 
       (2  (push (second action) state-stack) 
           (push act-token token-stack)  
           (if (setq hv (member (token-type act-token) spy :key #'ext-car))
             (print-spys spy-mode state-stack token-stack hv)  
             (if trace-mode (print-parse-state trace-mode state-stack token-stack)) 
           )
           (if old-token                                
             (progn (setq act-token old-token) (setq old-token nil))
             (return) 
           )
       )
       (3  (setq action 
             (funcall (get-fn-from-mark-type (second action) (first action) mark-fn-tab) 
               token-stack action act-token                                 
             )
           )
           (go case-begin)
       )  
       (4  (unless old-token (setq old-token act-token))
           (setq act-token 
             (make-token :type (second action)
                         :val (when (fourth action)
                                (multiple-value-setq (hv1 environment)
                                  (if environment
                                    (funcall (get-fn-from-index (fourth action) fn-tab) token-stack environment) 
                                    (funcall (get-fn-from-index (fourth action) fn-tab) token-stack)
                                  )
                                )
                              )
                              ; +*
             )   
           )
           (when *semantic-error 
             (setq parse-error t) 
             (print-semantic-error-message "error"   inp-state *semantic-error semantic-error-tab token-stack)
             (setq *semantic-error nil)
           )
           (when *semantic-warning
             (print-semantic-error-message "warning" inp-state *semantic-warning semantic-error-tab token-stack)
             (setq *semantic-warning nil)                      ; corrected 14.8.92
           )
           (dotimes (ai (third action))
             (pop state-stack) (pop token-stack)
           )
           ;(if trace-mode (print-parse-state trace-mode state-stack token-stack))
       )                                    
       (t  (error "unknown action type"))                           
     )
     (go inner-loop-begin)
     ; inserted 21.8.92
   )
  ) 
 )
)  
; new version 21.8.92 moved here from fast-patch replacing C21.8.92
; new version 20.8.92 moved here from on-line-patch replacing B21.8.92
; new version 31.7.92 moved here from environ-patch replacing A21.8.92
; new version 5.4.1991

; moved get-parse-tab to fast-p-grammar-support 15.7.92    

