(in-package 'fast-parser)

(export '(on-line-parse))

(provide "on-line-parser")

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
                (format t "~&unexpected end of input after line nr. ~a : ~a~% one of ~a expected~%"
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
; angepasste Version 19.8.92

; kann mit altem gii arbeiten 

(defun on-line-parse (&key (grammar (opt-val *default-grammar (make-grammar))) 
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
                              &aux inp-state act-token old-token action parse-error 
                                   state-stack token-stack overread (token-count 0) dummy-t-type  
                                   (lexical-error nil) hv hv1 (inp-object (read-line)) (intern-line-nr 1)
                     )
 "parst von standard-input gemaess angegebener Grammatik"
 ; abgeleitet von fast-parse
 (if (symbolp spy) 
   (setq spy (list spy)) 
   (unless (listp spy) (error "on-line-parse>> spy should be a list, not ~s" spy))
 )   
 (unless spy-mode (setq spy-mode trace-mode))  
 (setq *semantic-error nil *semantic-warning nil) 
 (when (and raw-mode (eq ignore-val 'ignore))  (setq ignore-val nil))
 ; korrekt ?
 (init-parse-state)
 (loop 
 (with-input-from (inp-state inp-object)
  (setf (gii::str-inp-state-act-line-nr inp-state) intern-line-nr)
  (block outer-loop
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
   (loop   
     (when (and (eq (token-type act-token) start-sym)
                old-token  
                ; inserted 6.4.1991 old-token = nil ergibt Fehler
                (eq (token-type old-token) nil)  ; nil steht fuer eof oder eoi
                (not (cdr state-stack)) 
                (eq (first state-stack) 0)
                (not token-stack)
           )    
       (push act-token token-stack)  
       (if trace-mode (print-parse-state trace-mode state-stack token-stack))
       (return-from on-line-parse       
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
         parse-tab inp-state act-token overread t
       )
     )     
     (when trace-mode 
       (unless (eq (token-type act-token) dummy-t-type)
         (format t "token-type changed: ") 
         (print-token act-token trace-mode)
       )
     )
     (unless action
       (unless (token-type act-token)
               ; Bedeutung eof oder eoi erreicht
         (if (and parse-error (not (listen)))
           (return-from on-line-parse 'parse-error)
           (progn (setq inp-object (read-line))
                  (incf intern-line-nr)
                  (return-from outer-loop)
           )
         )
       )
       (setq parse-error t)
       (return)
     )          
     (when (= (length action) 3)  
       (setq action 
         (funcall (get-fn-from-mark-type (second action) (first action) mark-fn-tab) 
           token-stack action act-token                                 
         )
       )
     )  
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
   )
  )
  ) 
 )
 )
)  




    
