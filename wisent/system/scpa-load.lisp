;; SBCL 2.x has no USER package and does not accept (in-package 'name).
;; ScaPa's sources use both. This file is the entry point art-loader calls.
(unless (find-package "USER")
  (defpackage "USER" (:use "COMMON-LISP")))

#+sbcl
(sb-ext:without-package-locks
  (let ((common-lisp (find-package "COMMON-LISP")))
    (unless (find-package "LISP")
      (rename-package common-lisp (package-name common-lisp)
                      (adjoin "LISP" (package-nicknames common-lisp)
                              :test #'string=))))
  (defmacro in-package (designator)
    (let ((name (typecase designator
                  (string designator)
                  (symbol (symbol-name designator))
                  (cons (if (and (eq (car designator) 'quote)
                                 (symbolp (cadr designator)))
                            (symbol-name (cadr designator))
                            (error "Bad package designator ~S" designator)))
                  (t (error "Bad package designator ~S" designator)))))
      `(eval-when (:compile-toplevel :load-toplevel :execute)
         (setq *package* (sb-int:find-undeleted-package-or-lose ,name))))))

(in-package "USER")

(dolist (ai '("*" "+" "?" "AND" "ERG1" "FN" "EVERY" "RANGE" "SET" "NOT-SET"))
  (intern ai 'user)
)
; vorlaeufig

; eigentlich sollte hier
; #+cmu
; (setq EXT:*LOAD-IF-SOURCE-NEWER* :QUERY)
; stehen, aber das funktiniert nicht wie in der Dokumentation angegeben.
; Daher steht hier zun"achst mal
#+cmu
(setq EXT:*LOAD-IF-SOURCE-NEWER* :LOAD-SOURCE)

(let ((*default-pathname-defaults* 
       #+(and sun (not sparc) lucid (not lcl3.0))
       (pathname "/home/systeme/wisent/lucid2-system/")
       #+(and sun (not sparc) lcl3.0)
       (pathname "/home/systeme/wisent/lucid3-system/")
       #+(and sparc lucid)
       (pathname "/home/systeme/wisent/lucid-system/")
       #+apollo
       (pathname "/madlener/rrl/dok-sys/other-things/parser/")
       #+(and sun (not sparc) kcl)
       (pathname "/home/systeme/wisent/kcl-system/")
       #+(and sparc kcl)
       (pathname "/home/systeme/wisent/kcl-system/")
       #+(and sparc cmu)
       (pathname "/home/systeme/wisent/cmu-system/")
       #+clisp
       (pathname "/home/systeme/wisent/clisp-system/")
       #+sbcl
       (merge-pathnames #P"../sources/" *load-truename*)
       #-(or sbcl apollo lucid kcl lcl3.0 clisp (and sparc cmu))
         (progn
           (warn "There is no ScaPa-version prepared for your lisp.
If you try to load the system you are on your own.")
           (if (y-or-n-p "Do you want to try it anyway ?")
             #+sparc "/home/wisent/sources"
             #+(and sun (not sparc)) "/home/systeme/wisent/sources"
             #-(or sun sparc) *default-pathname-defaults*
             (error "abort")
           )
         )     
      )
     )
  #+(or kcl cmu clisp) (load "anpassungen" :verbose nil)
  #-(or kcl cmu lucid clisp) (load "generalized-anpassungen" :verbose nil)
  (provide "scpa-load")
  #+kcl (terpri)
  (format t "loading the general-input-interface (v4.2)...")
  (load "gii4_2" :verbose nil)
  (format t "done~%")
  (use-package 'gii)
  ; Gewaehrleistung der Rueckwaertskompatibilitaet
  (load "scan-load1" :verbose nil)
  (load "load-fast-p" :verbose nil)  
)

; new file version 24.8.92

