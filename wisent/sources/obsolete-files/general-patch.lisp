(in-package 'fast-parser)

(defun fast-get-parse-action (state t-type parse-tab inp-state act-token overread)
  "sucht nach parse-action zu state state und Symbol t-type"  
  (let ((hv1 (primitive-fast-get-parse-action act-token t-type (svref parse-tab state))))
   ; changed 9.4.1991 war let*
             ; changed 9.4.1991 war (assoc t-type (svref parse-tab state)))) 
    (if hv1 (values hv1 nil)
      (progn (unless overread
              (if t-type
              (format t "parse-error in line nr. ~a : ~a~% position ~a : one of ~a expected~% instead of ~a ~s~%" 
               (input-act-line-nr inp-state) (input-act-line inp-state) 
               (1+ (- (input-act-pos inp-state) (input-act-line-start inp-state)))
               (mapcar #'car (svref parse-tab state)) t-type (token-string act-token)
              )
              (format t "unexpected end of input after line nr. ~a : ~a~% one of ~a expected~%"
                (input-act-line-nr inp-state) (input-act-line inp-state) 
                (mapcar #'car (svref parse-tab state))
              )
              ) 
             )
             (values nil t) 
      ) 
    )
  )
) 
