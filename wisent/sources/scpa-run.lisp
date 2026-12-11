(in-package 'fast-parser)

; Datei ist mehr oder weniger unfertig 

#-clisp(require 'fast-parser-runtime-support)

#-clisp(require "scpa-general-tools")
; inserted 15.7.92  

#-clisp(require "fast-p-grammar")  
; inserted 5.4.1991  

#-clisp(require "fast-p")
; inserted 10.4.1991 (wegen get-parse-tab)

#-clisp(require 'gii)

#-clisp(require 'gii4)

(provide "scpa-parse")

(export '(scpa-parse))
; inserted 12.8.92

(use-package 'gii)

; acceptable-token-type moved to fast-p-run 21.8.92

(defun get-all-acceptable-token (token token-fn-tab &optional actions-record
                                 &aux (erg nil) (token-kopie (copy-token token)) hv
                                )
  (if (consp (token-type token))
    (let ((replace-flag nil))
      (when (setq hv (cdr (assoc (token-type token-kopie) token-fn-tab :test #'equal)))
        (setf (token-val token-kopie) (funcall hv token-kopie))
        (when (acceptable-token-type (token-type token-kopie) actions-record)
          (push token-kopie erg)
        )
        (setq replace-flag t)
      )
      (dolist (ai (token-type token) (nreverse erg))
        (when replace-flag (setq token-kopie (copy-token token) replace-flag nil))
        (if (setq hv (cdr (assoc ai token-fn-tab)))
          (progn (setf (token-type token-kopie) ai)
                 (setf (token-val token-kopie) (funcall hv token-kopie))
                 (when (acceptable-token-type (token-type token-kopie) actions-record)
                   (push token-kopie erg)
                 )
                 (setq replace-flag t)
          )
          (when (acceptable-token-type ai actions-record)
            (setf (token-type token-kopie) ai) (push token-kopie erg) (setq replace-flag t)
          )
        )
      )
    )
    (progn
      (when (setq hv (cdr (assoc (token-type token-kopie) token-fn-tab)))
        (setf (token-val token-kopie) (funcall hv token-kopie))
      )
  ; (print-token token-kopie t)
      (when (acceptable-token-type (token-type token-kopie) actions-record) (push token-kopie erg))
      erg
    )
  )
)
; new 25.7.92
; new version 11.8.92

(defstruct parser-bt-state
  set-back-val
  pos
  act-token
  old-token
  action
  parse-error
  state-stack
  token-stack
  token-count
  environment
  semantic-warnings
  ; inserted 14.8.92  
)
; new 25.7.92
; new version 11. & 12.8.92

(defmacro treat-parse-error ()
  ";;i"
  '(if parser-bt-states
     (progn
       (setq act-token (parser-bt-state-act-token (car parser-bt-states))
             old-token (parser-bt-state-old-token (car parser-bt-states))
             action    (parser-bt-state-action (car parser-bt-states))
             parse-error (parser-bt-state-parse-error (car parser-bt-states))
             state-stack (parser-bt-state-state-stack (car parser-bt-states))
             token-stack (parser-bt-state-token-stack (car parser-bt-states))
             ; token-count (parser-bt-state-token-count (car parser-bt-states))
             environment (parser-bt-state-environment (car parser-bt-states))
             pos (parser-bt-state-pos (car parser-bt-states))
             semantic-warnings (parser-bt-state-semantic-warnings (car parser-bt-states))
       )     ; inserted 14.8.92 
       (set-input-back inp-state (parser-bt-state-set-back-val (car parser-bt-states)))
       (when trace-mode
         (format t "backtracking~%")
         ; (format t "~a~%" parser-bt-states)
       )
       (pop parser-bt-states)
       (case pos (1 (go backtrack-einstieg1)) (2 (go backtrack-einstieg2)))
     )
     (progn 
       (when semantic-warnings
         (dolist (ai semantic-warnings)
           (apply #'print-semantic-error-message ai)
         )
         (setq semantic-warnings nil)
       )
       (setq parse-error t)
     )
     ; changed 14.8.92 war (setq parse-error t)
   )
)
; new 11.8.92
; new version 12.8.92

(defun scpa-parse (inp-object &key (grammar (opt-val *default-grammar (make-grammar))) 
                                   (parse-tab (get-parse-tab grammar t)) 
                                   (start-sym (get-start-sym grammar))
                                   (ignore-val (get-ignore-val grammar))
                                   (trace-mode nil) (raw-mode nil) 
                                   (token-fn-tab (get-token-fn-tab grammar))
                                   (mark-fn-tab (get-mark-fn-tab grammar))
                                   (fn-tab (get-fn-tab grammar)) (scanner (get-scanner grammar))
                                   (semantic-error-tab (get-semantic-error-tab grammar))
                                   talk (token-info-step 200) (spy nil) (spy-mode nil)
                                   (environment nil) (backtrack-mode nil) (environ-copy-fn #'identity)
                              &aux inp-state act-token old-token action parse-error 
                                   state-stack token-stack overread (token-count 0) dummy-t-type  
                                   (lexical-error nil) hv hv1 act-token-list parser-bt-states (erg nil)
                                   pos semantic-warnings   (stream-p-flag (streamp inp-object))
                  )                    ; inserted 14.8.92
 "parst das Inputobjekt inp-object gemaess angegebenen parse-tab und start-sym"  
 (if (symbolp spy) 
   (setq spy (list spy)) 
   (unless (listp spy) (error "scpa-parse>> spy should be a list, not ~s" spy))
 )   
 (unless spy-mode (setq spy-mode trace-mode))  
 (setq *semantic-error nil *semantic-warning nil) 
 (when (and raw-mode (eq ignore-val 'ignore))  (setq ignore-val nil))
 ; korrekt ?
 (init-parse-state) 
 (with-input-from (inp-state inp-object)
  (prog ()
   loop1-begin
   (multiple-value-setq (act-token inp-state lexical-error)
     (if raw-mode
         (get-next-primitive-token inp-state ignore-val)
         (cc-get-next-token inp-state ignore-val scanner) 
     )                                          
   )
   (when lexical-error (setq parse-error t))
   (setq act-token-list
     (get-all-acceptable-token act-token token-fn-tab (svref parse-tab (first state-stack))) 
   )
   (dolist (ai (cdr act-token-list))
     (push (make-parser-bt-state :set-back-val (get-input-set-back-val inp-state)
                                 :pos 1 :act-token ai :old-token old-token :action nil
                                 :parse-error parse-error :semantic-warnings semantic-warnings
                                                         ; inserted 14.8.92
                                 :state-stack state-stack :token-stack token-stack
                                 ; :token-count token-count
                                 :environment (if environment (funcall environ-copy-fn environment) nil)
           )
           parser-bt-states
     )
   )
   (if act-token-list
     (setq act-token (car act-token-list))
     (if (and stream-p-flag (not (token-type act-token)))
       (if parse-error
         (treat-parse-error)
         (progn (unread-char (read-char inp-object))
                (go loop1-begin)
         )
       )
       (treat-parse-error)
     )
   )
   backtrack-einstieg1 
   (when talk 
     (incf token-count)
     (when (zerop (mod token-count token-info-step))
       (when parse-error (terpri)) (format t "~a..." token-count)
     )
   )
   (when trace-mode (print-token act-token trace-mode))
   (setq old-token nil)
   loop2-begin
     (when (and (eq (token-type act-token) start-sym)
                old-token  
                ; inserted 6.4.1991 old-token = nil ergibt Fehler
                (eq (token-type old-token) nil)  ; nil steht fuer eof oder eoi
                (not (cdr state-stack)) 
                (eq (first state-stack) 0) (not token-stack)
           )
       (push act-token token-stack)  
       (when trace-mode (print-parse-state trace-mode state-stack token-stack))
       (when parse-error
         (treat-parse-error)
       )
       (if backtrack-mode
         (progn
           (unless parse-error
             (when semantic-warnings
               (dolist (ai semantic-warnings)
                 (apply #'print-semantic-error-message ai)
               )
               (setq semantic-warnings nil)
               (when parser-bt-states (format t "searching for next solution~%"))
             )
             ; inserted 14.8.92
             (push
               (if environment
                 (list (token-val act-token) act-token environment)
                 (list (token-val act-token) act-token)
               )
               erg
             )
           )
           (when parser-bt-states (treat-parse-error))
           (when semantic-warnings
             (dolist (ai semantic-warnings)
               (apply #'print-semantic-error-message ai)
             )
             ; (setq semantic-warnings nil)
           )
           ; inserted 14.8.92
           (return-from scpa-parse (if erg erg 'parse-error))
         )
         (return-from scpa-parse
           (if parse-error 'parse-error
             (if environment
               (values (token-val act-token) act-token environment)
               (values (token-val act-token) act-token)
             )
           )
         )
       )
     )  
     (when trace-mode (setq dummy-t-type (token-type act-token)))
     (multiple-value-setq (action overread) 
       (fast-get-parse-action 
         (first state-stack) (token-type act-token) 
         parse-tab inp-state act-token (or overread parser-bt-states) stream-p-flag
       )                               ; corrected 13.8.92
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
           (progn (treat-parse-error)
                  (fast-get-parse-action 
                    (first state-stack) (token-type act-token) 
                    parse-tab inp-state act-token (or overread parser-bt-states) nil
                  ) 
                  (return-from scpa-parse 'parse-error)
           )
           (go loop1-begin)
         )
         (progn
           (treat-parse-error)
           (unless (token-type act-token) (return-from scpa-parse 'parse-error))
                   ; Bedeutung eof oder eoi erreicht
           (go loop1-begin)
         )
       )
     )          
     backtrack-einstieg2   
     (case (length action) 
       (2  (push (second action) state-stack) 
           (push act-token token-stack)  
           (if (setq hv (member (token-type act-token) spy :key #'ext-car))
             (print-spys spy-mode state-stack token-stack hv)  
             (when trace-mode (print-parse-state trace-mode state-stack token-stack)) 
           )
           (if old-token                                
             (progn (setq act-token old-token) (setq old-token nil))
             (go loop1-begin) 
           )
       )
       (3  (if (get-fn-from-mark-type (second action) (first action) mark-fn-tab nil) 
             (setq action 
               (funcall (get-fn-from-mark-type (second action) (first action) mark-fn-tab) 
                        token-stack action act-token                                 
               )
             )
             (progn
               (dolist (ai (cdr (third action)))
                 (push (make-parser-bt-state :set-back-val (get-input-set-back-val inp-state)
                                             :pos 2 :act-token act-token :old-token old-token
                                             :action ai :parse-error parse-error :semantic-warnings semantic-warnings
                                                                                 ; inserted 14.8.92
                                             :state-stack state-stack :token-stack token-stack
                                             ; :token-count token-count
                                             :environment (if environment (funcall environ-copy-fn environment) nil)
                       )
                       parser-bt-states
                 )
               )
               (unless (setq action (car (third action)))
                 (treat-parse-error)
                 (go loop2-begin)
               )
             )
           )
           (go backtrack-einstieg2)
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
             )   
           )
           (when *semantic-error 
             (treat-parse-error)
             (print-semantic-error-message "error"   inp-state *semantic-error semantic-error-tab token-stack)
             (setq *semantic-error nil)
           )
           (when *semantic-warning
             (when parser-bt-states
               (push (list "warning" inp-state *semantic-warning semantic-error-tab token-stack) semantic-warnings)
               (print-semantic-error-message "warning" inp-state *semantic-warning semantic-error-tab token-stack)
             )                                                   ; corrected 14.8.92
             ; changed 14.8.92 war (print-semantic-error-message "warning" inp-state *semantic-warning semantic-error-tab token-stack)
             (setq *semantic-warning nil)
           )
           (setq state-stack (nthcdr (third action) state-stack)
                 token-stack (nthcdr (third action) token-stack)
           )
           ;(when trace-mode (print-parse-state trace-mode state-stack token-stack))
       )                                    
       (t  (error "unknown action type"))                           
     )
     (go loop2-begin)
  )
 )
)
; new version 20.8.92 moved here from scpa-on-line-patch replacing A21.8.92
; new 25.7.92
; new version 11. & 12.8.92 
