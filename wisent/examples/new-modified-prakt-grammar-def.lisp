;; Eine modifizierte Grammatik fuer die im Praktikum verwendeten Spezifikationssprache

(in-package 'user)

(require "scpa-load") 

(require "fast-p-test") ; fuer ein gespraechigeres Demo

#-(and sun (not sparc) LCL3.0) (load "new-modified-prakt-grammar-scanner")
; inserted 3.5.1991                   ; new- inserted 9.4.1991
#+(and sun (not sparc) LCL3.0) (load "new-modified-prakt-grammar-scanner-lisp3")
; inserted 3.5.1991
       
(defparameter *modified-prakt-grammar (make-grammar)) 

(setf (grammar-scanner *modified-prakt-grammar) 'modified-prakt-grammar-scan)  
                                                                     ; changed e to a
(setf (grammar-terminals *modified-prakt-grammar) 
  '(nil ident ignore operator tag |:=| dp-f)  
                                  ; corrected 17.4.1991  ; -> --> == removed from terminals
  ; sowie #\, #\( #\) #\_ #\# #\: #\< #\> #\[ #\]  #\- 
)

(setq *keywords 
  '(specification begin end exports imports sorts functions 
    variables equations when properties constructors ac-operators
    c-operators ordering lrpo precedence status theorems l r m e o f   
     -> --> == 
   ) ; new here from terminals 17.4.1991
)  

(setf (grammar-terminals *modified-prakt-grammar)  
  (union (grammar-terminals *modified-prakt-grammar) *keywords) 
) 

(defun get-keywords () *keywords)

(setf (grammar-token-fn-tab *modified-prakt-grammar)
  `((name . ,#'(lambda (token)   
                 (default-keyword-translation token (get-keywords) nil 'ident 'name) 
               )   
    )
               ; changed 9.4.1991
    (number . ,#'(lambda (token)  
                   (setf (token-val token) 0) 
                   (dotimes (ai (length (token-string token)) (token-val token)) 
                     (setf (token-val token)  
                       (+ (* 10 (token-val token)) 
                          (- (char-code (char (token-string token) ai))
                             (char-code #\0)
                          )
                       )
                     )
                   ) 
                   (setf (token-type token) 'tag)
                 )
    ) 
    (operator . ,#'(lambda (token)   
                     (default-keyword-translation token (get-keywords))
                   )
    )
                                                                      ; nil 'operator removed 17.4.1991
    ; inserted 9.4.1991
   ) 
) 

(setf (grammar-start-sym *modified-prakt-grammar) 'specification-def)  

; (setf (grammar-fn-tab *modified-prakt-grammar) <a-semantic-action-tab>)

;(unless (eq (read-grammar-rule-base #P"modified-prakt-grammar" *modified-prakt-grammar) 
;            ; Someone did it at least on paper  
;            'parse-error
;        )  
;  (pgen1 :grammar *modified-prakt-grammar)
;  ; Simply try...
;)

(unless (eq (tread-grammar-rule-base #P"new-modified-prakt-grammar" *modified-prakt-grammar)
            'parse-error
        )
  (tpgen2 :grammar *modified-prakt-grammar)
)  
; fuer ein gespraechigeres Demo 
