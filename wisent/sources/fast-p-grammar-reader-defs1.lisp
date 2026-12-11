(in-package 'fast-parser)

(provide "grammar-reader-defs")

(require "fast-p-grammar")

(require "fast-p-grammar-support")
; inserted 24.7.92 wegen compile-grammar

(require "fast-p") 
; changed 10.4.1991 war (require 'fast-parser-generator)

(require 'fast-parser-runtime-support)

(require "grammar-reader-scanner")   ; scpa-test3-scanner 

(require "grammar-trans")  ; inserted 6.4.1991

(defvar *grammar-reader-grammar (make-grammar)) 

(setf (grammar-scanner *grammar-reader-grammar) 'grammar-reader-scanner)
                                                ; changed 10.4.1991 war #'
(setf (grammar-token-fn-tab *grammar-reader-grammar)
  `((number . ,#'(lambda (token)  
                   (setf (token-val token) 0)
                   (setf (token-type token) 'action-index)
                   ; inserted 15.5.1991
                   (dotimes (ai (length (token-string token)) (token-val token)) 
                     (setf (token-val token)  
                       (+ (* 10 (token-val token)) 
                          (- (char-code (char (token-string token) ai))
                             (char-code #\0)
                          )
                       )
                     )
                   )
                 )
    ) 
    (nonterminal . ,#'(lambda (token) (intern (string-upcase (token-string token))))) 
                                      ; changed 9.4 & 10.4.1991 war (read-from-string (token-string token)) 
                                     ; (setf (token-val token) ... removed 17.4.1991
    (terminal . ,#'(lambda (token)    
                    (let (hv)         
                     (dotimes (ai (length (token-string token))) 
                       (push (char (token-string token) ai) hv)
                     )  
                     (if (= (length hv) 3) ; Terminal besteht aus einzelnem Zeichen
                       (second hv)
                       (cons 'and (nreverse (cdr (butlast hv))))
                     ) 
                     ; changed 8.4.1991 
                     ; (setf (token-val token) ... removed 17.4.1991
                    )
                    ; koennte noch etwas optimiert werden
                   )  
    ) 
    ; spaeter eventuell keywords und terminals entsprechend ergaenzen
    (special-nonterminal . ,#'(lambda (token)  
                                (setf (token-type token) 'nonterminal)
                                (intern (subseq (token-string token) 1))
                              )
    )
                                ; corrected 17.4.1991
                                ; comment moved here 14.8.92 wegen kcl bug 
    ; inserted 9.4.1991
   )
)   
; Evaluator Base

(setf (grammar-terminals *grammar-reader-grammar)
  '(terminal nonterminal action-index ekl-auf ekl-zu mkl-auf mkl-zu stern plus ignore --> nil < > kl-auf kl-zu) 
)                        ; changed 15.5.1991 war number
; Terminals
                                                                                                
(setf (grammar-start-sym *grammar-reader-grammar) 'context-free-grammar)
; Start Symbol

(setf (grammar-rle-base *grammar-reader-grammar)
 '(; (context-free-grammar (1 rules))
   ; changed to comment 15.5.1991
   (context-free-grammar (2) (3 rule context-free-grammar))
    ; changed 15.5.1991 war rules    ; changed 15.5.1991 war rules
   ; (rule (1 core-rule))
   ; changed to comment 15.5.1991  
   (rule (4 nonterminal --> rule-bottom #\;))
    ; changed 15.5.1991 war core-rule  
   (rule-bottom (5 single-right-side more-right-sides))
   (single-right-side (6 bexpr-list opt-action-index))
   (opt-action-index (2) (7 < action-index >))
   (more-right-sides (2) (3 #\| single-right-side more-right-sides))
                                ; corrected 2.5.1991
   (bexpr-list (2) (3 bexpr bexpr-list))
   (bexpr (1 nonterminal) (1 terminal) (8 ekl-auf bexpr ekl-zu)
                                       ; changed 15.5.1991 war (1 ekl-expr)
          ; 17.5.1991 (1 kl-expr) replaced by : 
          (10 kl-auf bexpr rest-bexpr-alternatives kl-zu)
          (11 bexpr stern) (12 bexpr plus)
          (9 mkl-auf bexpr terminal mkl-zu)
          ; changed 15.5.1991 war (1 mkl-expr)
   )
   ; (ekl-expr (8 ekl-auf bexpr ekl-zu))
   ; changed to comment 15.5.1991 
   ; (mkl-expr (1 core-mkl-expr))
   ; changed to comment 15.5.1991
   ; (mkl-expr (9 mkl-auf bexpr terminal mkl-zu))
   ; changed to comment 15.5.1991
      ; changed 15.5.1991 war core-mkl-expr
   ;(kl-expr (10 kl-auf bexpr rest-bexpr-alternatives kl-zu) (11 bexpr stern)
   ;                          ; changed 15.5.1991 war bexpr-alternatives  
   ;         (12 bexpr plus) ; (7 kl-auf bexpr kl-zu)
   ;)                        ; changed to comment 15.5.1991
   ; (kl-expr ...) changed to comment 17.5.1991
   ; (bexpr-alternatives (3 #\| bexpr rest-bexpr-alternatives))
   ; changed to comment 15.5.1991          
   (rest-bexpr-alternatives (2) (3 #\| bexpr rest-bexpr-alternatives))
   ; (action-index (1 number))
   ; changed to comment 15.5.1991
  )                   ; vorlaeufig, spaeter eventuell auch nonterminal
)   
; Grammar Base   

;(setf (grammar-mark-fn-tab *grammar-reader-grammar)
;  `((nil 
;     (kl-zu . ,#'(lambda (token-stack action act-token) (second (third action))))
;    )
;   ) 
;) 
; Conflict Resolution Base
   
(setf (grammar-fn-tab *grammar-reader-grammar)  
  `((1 . ,#'(lambda (token-st) (t-val 1)))
    (2 . ,#'(lambda (token-st) (declare (ignore token-st)) nil)) 
    (3 . ,#'(lambda (token-st) (cons (t-val 2) (t-val 1))))
    ; (4 . ,#'(lambda (token-st) (list 'rule (t-val 4) (t-val 2)))) 
    (4 . ,#'(lambda (token-st) (cons (t-val 4) (t-val 2)))) 
    ; (5 . ,#'(lambda (token-st) (cons 'right-sides (cons (t-val 2) (t-val 1)))))  
    (5 . ,#'(lambda (token-st) (cons (t-val 2) (t-val 1))))  
    (6 . ,#'(lambda (token-st) (if (t-val 1) (cons (t-val 1) (t-val 2)) (t-val 2))))
    (7 . ,#'(lambda (token-st) (t-val 2))) 
    (8 . ,#'(lambda (token-st) (list '? (t-val 2)))) 
    (9 . ,#'(lambda (token-st) (list 'list-with-trenner (t-val 3) (t-val 2)))) 
    (10 . ,#'(lambda (token-st) (if (t-val 2)
                                  (cons 'or (cons (t-val 3) (t-val 2)))
                                  (t-val 3)
                                )
                                ; changed 15.5.1991 war (cons 'or (cons (t-val 3) (t-val 2)))
             )
    )        ; corrected 24.7.92
    (11 . ,#'(lambda (token-st) (list '* (t-val 2)))) 
    (12 . ,#'(lambda (token-st) (list '+ (t-val 2)))) 
   )
) 
; Semantic Base  

(pgen1 :grammar *grammar-reader-grammar)

#+(and sun (not sparc) kcl) (eval-when (load) (compile-grammar *grammar-reader-grammar))
  ; changed 16.8.92 wegen Problemen mit kcl auf sparc ; war kcl
; Alternative:
; #+kcl (compile-grammar *grammar-reader-grammar :optimize-only t)
; inserted 15.8.92 wegen kcl compile-Problem

#+(and sparc kcl)
(eval-when (eval load)  
  (compile-grammar *grammar-reader-grammar) ; :optimize-only t)
)
; gab im urspr"unglichen Ansatz Probleme (s.a. general-tools.lsp)
; kcl auf sparc schafft es nicht, diese Datei vern"unftig zu kompilieren
; inserted 16.8.92

#+(and (not sparc) (not sun) kcl)
(eval-when (eval load)  
  (compile-grammar *grammar-reader-grammar) ; :optimize-only t)
)
; inserted 21.8.92
; not more than a good guess

#-(or kcl cmu)
(compile-grammar *grammar-reader-grammar)
; uncommented 24.7.92
; #+kcl inserted 15.8.92 s.o.
; changed #-kcl to #-(or kcl cmu) 17.8.92

#+cmu
(compile-grammar *grammar-reader-grammar :optimize-only t)
; inserted 17.8.92 wegen cmu Problem

; moved read-context-free-grammar to fast-p-grammar-reader 15.7.92
; moved read-grammar-rule-base to fast-p-grammar-reader 15.7.92
