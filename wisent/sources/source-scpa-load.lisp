(in-package 'user)

(dolist (ai '("*" "+" "?" "AND" "ERG1" "FN" "EVERY" "RANGE" "SET" "NOT-SET"))
  (intern ai 'user)
)
; vorlaeufig

; moved some things here to anpassungen 17.8.92

(unless (find-package 'scanner-generator)
  (make-package 'scanner-generator)
)

(unless (find-package 'fast-parser)
  (make-package 'fast-parser)
)

; eigentlich sollte hier
; #+cmu
; (setq EXT:*LOAD-IF-SOURCE-NEWER* :QUERY)
; stehen, aber das funktiniert nicht wie in der Dokumentation angegeben.
; Daher steht hier zun"achst mal
#+cmu
(setq EXT:*LOAD-IF-SOURCE-NEWER* :COMPILE)
#+lucid (proclaim '(optimize (compilation-speed 0) (speed 3)))
; inserted 24.8.92
#+lucid
(compiler-options :tail-merge t)

(let ((*default-pathname-defaults* 
         #+(and sun (not sparc) lucid (not lcl3.0))
          (pathname "/usr/local/parse-gen/sources/")
         #+(and sun (not sparc) lcl3.0)
          (pathname "/usr/local/parse-gen/sources/")
         #+(and sparc lucid)
          (pathname "/usr/local/parse-gen/sources/")
         #+apollo
          (pathname "/madlener/rrl/dok-sys/other-things/parser/")
         #+(and sun (not sparc) kcl)
          (pathname "/usr/local/parse-gen/sources/")
         #+(and sparc kcl)
          (pathname "/home/sohns/parse-gen/sources/")
         #+(and sparc cmu)
          (pathname "/home/systeme/wisent/sources/")
         #-(or apollo lucid kcl lcl3.0 (and sparc cmu))
         (progn
           (warn "There is no scpa-version prepared for your common-lisp.
If you try to load the system you are on your own.")
           (if (y-or-n-p "Do you want to try it anyway ?")
             #+sparc "/usr/local/parse-gen/sources"
             #+(and sun (not sparc)) "/usr/local/parse-gen/sources"
             #-(or sun sparc) *default-pathname-defaults*
             (error "abort")
           )
         )     
      )
     )
  #+cmu (declare (optimize (speed 3) (compilation-speed 0) (space 1)
                           (debug 0) (safety 3)
                 )
        )
  #+(or kcl cmu) (load "anpassungen" :verbose nil)
  #-(or kcl cmu lucid) (load "generalized-anpassungen" :verbose nil)
  (provide "scpa-load")
  #+kcl (terpri)
  (format t "loading the general-input-interface (v4.2.1)...")
  (load "gii4_2" :verbose nil)
  (format t "done~%")
  (use-package 'gii)
  ; Gewaehrleistung der Rueckwaertskompatibilitaet
  (load "scan-load1" :verbose nil)
  (load "load-fast-p" :verbose nil)  
)
#+lucid (unproclaim '(optimize (compilation-speed 0) (speed 3)))
; inserted 24.8.92

; new file version 24.8.92
