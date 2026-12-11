(in-package 'fast-parser) 

(provide "fast-p-grammar")

(provide "keyword-grammar")
; inserted 14.8.92

#-clisp(require "scpa-general-tools") 

(export '(token token-p token-type token-string token-val make-token copy-token 
          make-grammar grammar-start-sym grammar-rle-base grammar-terminals grammar-ext-op-tab
          grammar-token-fn-tab grammar-mark-fn-tab grammar-fn-tab grammar-scanner grammar-ignore-val 
          token-st t-val
         )
) 

(defstruct token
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
  (keywords nil :type list)   
  ; inserted 8.4.1991 ; uncommented 14.8.92
  (keyword-trans-tab nil :type list) 
  ; inserted 8.4.1991 ; uncommented & corrected 14.8.92
  (keyword-classes (make-hash-table) :type (or null hash-table))
  ; inserted 14.8.92
)  
; new version 6.4.1991  

(defun make-dummy-grammar () 
  (make-grammar :start-sym (gensym) :rle-base (list (gensym)) :terminals (list (gensym))
                :ext-op-tab (list (gensym)) :parse-tab nil :token-fn-tab nil
                :mark-fn-tab nil :fn-tab nil :scanner (gensym)
                :ignore-val nil :checked nil :keyword-classes nil
  )                                          ; inserted 14.8.92
) 
; new 6.4.1991  

