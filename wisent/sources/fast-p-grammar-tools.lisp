(in-package 'fast-parser)

#-clisp(require "fast-p-grammar")  

#-clisp(require "fast-p-grammar-support")

#-clisp(require "scpa-general-tools")

(provide "fast-p-grammar-tools")

(export '(solve-parse-tab view-parse-tab))

(defun view-parse-tab (&optional (grammar *default-grammar)
                       ; changed 13.7.92 war grammar
                       &key (from nil) (to nil) (states nil)
                       &aux (parse-tab (grammar-parse-tab grammar))
                      )     
  "view a grammar-parse-tab"
 (if parse-tab
  (if (vectorp parse-tab) 
    (progn   
      (if states
        (progn 
         (when (symbolp states) (setq states (list states)))
         (if to
          (unless from (setq from 0))
          (if from 
            (setq to (length parse-tab))  
            (setq to -1 from -1)
          )
         ) 
        )
        (progn (unless from (setq from 0))
               (unless to (setq to (length parse-tab)))
        ) 
      ) 
      (dotimes (ai (length parse-tab))
        (when (or (and (>= ai from) (<= ai to))
                  (member ai states)
              )
          (format t "state ~a: ~a~%" ai (svref parse-tab ai))
        )
      ) 
    )
    (warn "parse-tab is of wrong type. No output.")
  )
  (warn "There is no parse-tab yet in your grammar")
 )
) 
; moved here from fast-p-test.lisp

; Die folgenden Funktionen er"offnen die M"oglichkeit
; willk"urlicher Konfliktaufl"osung f"ur alle Konfliktarten

(defun silent-describe-action-actions (action)
  (case (length action)
    (2 (format nil "shift and go to state ~a" (second action)))
    (4 (format nil "reduce to ~s <~a>" (second action) (fourth action)))
    (t (error "silent-describe-action-actions>> internal error"))
  )
)
; new 13.7.92

(defun choose-action (state dyn-action &aux nr)
  (setq nr
    (n_menue-auswahl
      (cons "hold dynamic action"
        (mapcar #'silent-describe-action-actions
                (third dyn-action)
        )
      )
      (format nil "Choose action (state ~s, next sym ~s, ~s on the stack)"
        state (car dyn-action) (second dyn-action)
      )
    )
  )
  (if (zerop nr) dyn-action (nth (1- nr) (third dyn-action)))
)
; new 13.7.92

(defun solve-parse-tab (&optional (grammar *default-grammar)
                        &key (from nil) (to nil) (states nil)
                        &aux (parse-tab (grammar-parse-tab grammar)) arg
                       )     
  "solve conflicts in a grammar-parse-tab by action-choose"
 (if parse-tab
  (if (vectorp parse-tab) 
    (progn   
      (if states
        (progn 
         (when (symbolp states) (setq states (list states)))
         (if to
          (unless from (setq from 0))
          (if from 
            (setq to (length parse-tab))  
            (setq to -1 from -1)
          )
         ) 
        )
        (progn (unless from (setq from 0))
               (unless to (setq to (length parse-tab)))
        ) 
      ) 
      (dotimes (ai (length parse-tab))
        (when (or (and (>= ai from) (<= ai to))
                  (member ai states)
              )
          (setq arg (svref parse-tab ai))
          (loop 
            (unless arg (return))
            (when (= (length (car arg)) 3)
              (setf (car arg) (choose-action ai (car arg)))
            )
            (pop arg)
          )
        )
      ) 
    )
    (warn "parse-tab is of wrong type. No output.")
  )
  (warn "There is no parse-tab yet in your grammar")
 )
)
; new 13.7.92

