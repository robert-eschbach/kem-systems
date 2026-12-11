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
(defun grr-number (token)
  (setf (token-val token) 0 (token-type token) 'action-index)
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

(defun grr-nonterminal (token)
  (intern (string-upcase (token-string token)))
)

(defun grr-terminal (token)
  (let (hv)         
    (dotimes (ai (length (token-string token))) 
      (push (char (token-string token) ai) hv)
    )  
    (if (= (length hv) 3) ; Terminal besteht aus einzelnem Zeichen
      (second hv)
      (cons 'and (nreverse (cdr (butlast hv))))
    )
  )
)

(defun grr-special-nonterminal (token)  
  (setf (token-type token) 'nonterminal)
  (intern (subseq (token-string token) 1))
)

(setf (grammar-token-fn-tab *grammar-reader-grammar)
  `((number . ,#'grr-number)
    (nonterminal . ,#'grr-nonterminal)
    (terminal . ,#'grr-terminal)
    (special-nonterminal . ,#'grr-special-nonterminal)
   )
)   
; Evaluator Base

(setf (grammar-terminals *grammar-reader-grammar)
  '(terminal nonterminal action-index ekl-auf ekl-zu mkl-auf mkl-zu stern plus ignore --> nil < > kl-auf kl-zu) 
)
; Terminals
                                                                                                
(setf (grammar-start-sym *grammar-reader-grammar) 'context-free-grammar)
; Start Symbol

(setf (grammar-rle-base *grammar-reader-grammar)
 '((context-free-grammar (2) (3 rule context-free-grammar))
   (rule (4 nonterminal --> rule-bottom #\;))
   (rule-bottom (5 single-right-side more-right-sides))
   (single-right-side (6 bexpr-list opt-action-index))
   (opt-action-index (2) (7 < action-index >))
   (more-right-sides (2) (3 #\| single-right-side more-right-sides))
   (bexpr-list (2) (3 bexpr bexpr-list))
   (bexpr (1 nonterminal) (1 terminal) (8 ekl-auf bexpr ekl-zu)
          (10 kl-auf bexpr rest-bexpr-alternatives kl-zu)
          (11 bexpr stern) (12 bexpr plus)
          (9 mkl-auf bexpr terminal mkl-zu)
   )
   (rest-bexpr-alternatives (2) (3 #\| bexpr rest-bexpr-alternatives))
  )
)   
; Grammar Base

(defun grr-1 (token-st) (t-val 1))
(defun grr-2 (token-st) (declare (ignore token-st)) nil)
(defun grr-3 (token-st) (cons (t-val 2) (t-val 1)))
(defun grr-4 (token-st) (cons (t-val 4) (t-val 2)))
(defun grr-5 (token-st) (cons (t-val 2) (t-val 1)))
(defun grr-6 (token-st) (if (t-val 1) (cons (t-val 1) (t-val 2)) (t-val 2)))
(defun grr-7 (token-st) (t-val 2))
(defun grr-8 (token-st) (list '? (t-val 2)))
(defun grr-9 (token-st) (list 'list-with-trenner (t-val 3) (t-val 2)))
(defun grr-10 (token-st) (if (t-val 2) (cons 'or (cons (t-val 3) (t-val 2))) (t-val 3)))
(defun grr-11 (token-st) (list '* (t-val 2)))
(defun grr-12 (token-st) (list '+ (t-val 2)))

   
(setf (grammar-fn-tab *grammar-reader-grammar)  
  `((1 . ,#'grr-1) (2 . ,#'grr-2) (3 . ,#'grr-3) (4 . ,#'grr-4)
    (5 . ,#'grr-5) (6 . ,#'grr-6) (7 . ,#'grr-7) (8 . ,#'grr-8)
    (9 . ,#'grr-9) (10 . ,#'grr-10) (11 . ,#'grr-11) (12 . ,#'grr-12)
   )
) 
; Semantic Base  

(pgen1 :grammar *grammar-reader-grammar)

#+(and kcl sparc)
(eval-when (eval load)  
  (compile-grammar *grammar-reader-grammar) :optimize-only t)
)

#+(and sun (not sparc) kcl)
(eval-when (load) (compile-grammar *grammar-reader-grammar :optimize-only t))

#-(or kcl cmu)
(compile-grammar *grammar-reader-grammar)

#+cmu
(compile-grammar *grammar-reader-grammar :optimize-only t)
