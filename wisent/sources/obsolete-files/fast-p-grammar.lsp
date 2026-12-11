(in-package 'fast-parser) 

(provide "fast-p-grammar")

(require "scpa-general-tools") 

(export '(token token-p token-type token-string token-val make-token copy-token 
          ; all moved here 10.4.1991 from fast-p-run
          make-grammar grammar-start-sym grammar-rle-base grammar-terminals grammar-ext-op-tab
          grammar-token-fn-tab grammar-mark-fn-tab grammar-fn-tab grammar-scanner grammar-ignore-val 
          ; semantic-action compiled-semantic-action token-eval-action compiled-token-eval-action 
          ; compile-grammar default-keyword-translation  
                            ; inserted 8.4.1991  
          ; all moved to fast-p-grammar-support 10.4.1991
          token-st t-val
         )         ; inserted 31.1.1992                         
) 

(defstruct token             ; 1
  type
  (string "" :type string)
  val
)    
; moved here 10.4.1991 from fast-p-run   

(defun terminal? (arg terminals)
  (or (characterp arg) (member arg terminals) (not arg))
)                                             ; inserted 7.4.1991
; nil cannot be a nonterminal but is a terminal that stands actual for eof or eoi 
; moved here 10.4.1991 from fast-p   
; changed 5.4.1991  
; arglist changed 6.4.1991

(defun nonterminal? (arg terminals)
  (not (terminal? arg terminals))
)               
; moved here 10.4.1991 from fast-p   
; changed 5.4.1991 
; arglist changed 6.4.1991

(defun get-rle1-list (sym base)                   ;
  (cdr (assoc sym base))
) 
; moved here 10.4.1991 from fast-p    

(defmacro t-val (n)
  `(token-val (nth (1- ,n) token-st))
)                          ; changed 5.4.1991 war user::token-st
; stark gegenueber dem Original geaendert
; declare special ausserhalb und fn (token-stack token-stack) waere auch eine Loesung gewesen  
; moved here 10.4.1991 from fast-p-run    

; vom Generierungsteil : 
;(defvar user::*terminals nil "Liste der Terminale")     ;  
;(defvar user::*start-sym) ; Startsymbol
;(defvar user::*rle-base)  ; Regelbasis 
;(defvar user::*ext-op-tab)  
; vom Run-Time-Teil :
;(defvar user::*token-fn-tab)       ; 5
;(defvar user::*mark-fn-tab)                       ; scan+parse1  
;(defvar user::*fn-tab)  ; 5   
;(defvar user::*semantic-error-tab nil)
        ; changed 5.4.1991 ; moved here 6.4.1991   

; moved opt-val to general-tools 15.7.92

; most changes to comment above 6.4.1991

(defun t_or_nil? (arg)
  (or (eq arg nil) (eq arg t))
)
; new 14.8.92

(defstruct grammar 
  (start-sym nil :type symbol)
  (rle-base nil :type list)
  (terminals nil :type list)
  (ext-op-tab nil :type list)
  (parse-tab nil :type (or null vector))
  (token-fn-tab nil :type list)
  (mark-fn-tab nil :type list)
  (fn-tab nil :type (or list vector hash-table))
  ; changed 15.7.92 war (fn-tab nil :type list)
  (scanner 'scanner-generator:c-get-next-token)
           ; changed 10.4.1991 war
           ; (if (fboundp 'scanner-generator:c-get-next-token) 
           ;   #'scanner-generator:c-get-next-token  
           ;   'scanner-generator:c-get-next-token
           ; ) 
  ; may be changed in the future
  (ignore-val 'ignore :type symbol)
  (improved nil :type (satisfies t_or_nil?))
                      ; changed 14.8.92 war (or nil t)   
  (checked (make-dummy-grammar) :type (or null grammar))
                                      ; changed 14.8.92 war grammar
  (semantic-error-tab nil :type list)  
  ; (keywords nil :type list)   
  ; inserted 8.4.1991
  ; (keyword-trans-tab :type list) 
  ; inserted 8.4.1991
)  
; new version 6.4.1991  

; war:
; (defstruct grammar 
;  (start-sym (opt-val user::*start-sym) :type symbol)
;  (rle-base (opt-val user::*rle-base) :type list)
;  (terminals (opt-val user::*terminals) :type list)
;  (ext-op-tab (opt-val user::*ext-op-tab) :type list)
;  (parse-tab (opt-val *parse-tab) :type (or null vector))
;  (token-fn-tab (opt-val user::*token-fn-tab) :type list)
;  (mark-fn-tab (opt-val user::*mark-fn-tab) :type list)
;  (fn-tab (opt-val user::*fn-tab) :type list)
;  (scanner (if (fboundp 'scanner-generator:c-get-next-token) 
;             #'scanner-generator:c-get-next-token  
;             'scanner-generator:c-get-next-token
;           ) 
;  )
;  (ignore-val 'ignore :type symbol)
;  (improved nil :type (or nil t))          ; inserted 6.4.1991
;  (checked (make-dummy-grammar) :type grammar)  ; inserted 6.4.1991  
;  (semantic-error-tab (opt-val *semantic-error-tab) :type list)  ; inserted 6.4.1991
;)    
; Variablenloesung nur noch fuer eine Uebergangszeit

(defun make-dummy-grammar () 
  (make-grammar :start-sym (gensym) :rle-base (list (gensym)) :terminals (list (gensym))
                :ext-op-tab (list (gensym)) :parse-tab nil :token-fn-tab nil
                :mark-fn-tab nil :fn-tab nil :scanner (gensym)
                :ignore-val nil :checked nil
  )  
) 
; new 6.4.1991  

; get-start-sym  get-fn-from-index get-rle-base reachable-syms 
; confirm-merged get-terminals get-ext-op-tab get-parse-tab 
; get-token-fn-tab get-mark-fn-tab get-fn-tab 
; get-scanner get-ignore-val get-semantic-error-tab 
; get-keywords get-keyword-trans-tab improve-grammar 
; compile-grammar calc-token-type-expr 
; default-keyword-translation  semantic-action 
; token-eval-action compiled-semantic-action (&rest body) 
; compiled-token-eval-action 
; all moved to fast-p-grammar-support 10.4.1991



