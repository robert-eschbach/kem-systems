(in-package 'fast-parser)

(provide "fast-p-grammar-reader")

#-clisp(require "fast-p-grammar")   

#-clisp(require "fast-p") 

#-clisp(require 'fast-parser-runtime-support)

#-clisp(require "grammar-reader-scanner")

#-clisp(require "grammar-trans")

#-clisp(require "grammar-reader-defs")

(export '(tread-grammar-rule-base))

(defun read-context-free-grammar (inp-obj start-sym 
                                  &aux (hv (fast-parse inp-obj :grammar *grammar-reader-grammar))
                                 ) 
 (if (eq hv 'parse-error)  hv
  ;(setq user::*rle-base 
     (transform-grammar hv start-sym)
  ;)
 )
) 
; name changed 6.4.1991 
; moved first from fast-p-grammar-trans 6.4.1991
; moved here from fast-p-grammar-reader-defs & fast-p-grammar-reader-defs1 15.7.92

(defun tread-context-free-grammar (inp-obj start-sym 
                                  &aux (ln (fast-parse inp-obj :grammar *grammar-reader-grammar :talk t))
                                 )                                                              ; inserted 8.4.1991
 (if (eq ln 'parse-error) ln
  ;(setq user::*rle-base   
     (progn (act1 "reading done~%starting grammar transformation...~%" "transformation done~%"
              ttransform-grammar start-sym 
            ) 
            ln
     )
  ;)
 )
) 
; new 6.4.1991
; moved here from fast-p-test 15.7.92

(defun read-grammar-rule-base (inp-obj grammar)
  (let (; (fn-tab (get-fn-tab grammar)) 
        ; changed to comment 13.5.1991
        (rle-base (grammar-rle-base grammar))  hv
       )           ; changed 8.4.1991 war get-rle-base
    (when (and rle-base (y-or-n-p "You have already got a rule-base. This action would overwrite it. Abort ?") )
      (error "abort")
    ) 
    (if (eq (setq hv (read-context-free-grammar inp-obj (grammar-start-sym grammar))) 'parse-error)  hv  
      (progn (setf (grammar-rle-base grammar) hv)        ; changed 7.4.1991 war get-start-sym
             (setf (grammar-improved grammar) t)
;             (unless fn-tab
;  (warn "If you change the grammar-fn-tab later on without caution\
;you will loose the system-generated fn-tab for the actual rule base\
;and then there may be undefined indices.")
;             ) 
;             (setf (grammar-fn-tab grammar) (append (grammar-fn-tab grammar) +fn-tab)) 
; changed to comment 7.5.1991
      ) 
    )
  ) 
) 
; new 6.4.1991 
; moved first from fast-p-grammar-trans 6.4.1991
; moved here from fast-p-grammar-reader-defs & fast-p-grammar-reader-defs1 15.7.92

(defun tread-grammar-rule-base (inp-obj grammar)
  (let (; (fn-tab (get-fn-tab grammar)) 
        ; changed to comment 13.5.1991
        (rle-base (grammar-rle-base grammar))  hv
       )           ; changed 8.4.1991 war get-rle-base
    (when (and rle-base (y-or-n-p "You have already got a rule-base. This action would overwrite it. Abort ?") )
      (error "abort")
    ) 
    (format t "Ok, read is next...")
                                  ;~% removed 9.4.1991
    (if (eq (setq hv (tread-context-free-grammar inp-obj (grammar-start-sym grammar))) 'parse-error)  hv  
      (progn (setf (grammar-rle-base grammar) hv)         ; changed 7.4.1991 war get-start-sym
             (setf (grammar-improved grammar) t)
;             (unless fn-tab
;  (warn "If you change the grammar-fn-tab later on without caution\
;you will loose the system-generated fn-tab for the actual rule base\
;and then there may be undefined indices.")
;             ) 
;             (setf (grammar-fn-tab grammar) (append (grammar-fn-tab grammar) +fn-tab))
; changed to comment 8.5.1991
      ) 
    )
  ) 
) 
; new 6.4.1991
; moved here from fast-p-test 15.7.92
