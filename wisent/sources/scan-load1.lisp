(in-package 'user)
#+kcl
(unless (find-package 'fast-parser)
  (make-package 'fast-parser)
  (use-package 'fast-parser)
)
; inserted 17.8.92 wegen kcl-Problemen
(format t "loading the scanner-generator...") (force-output)
; changed to comment 7.5.92 uncommented 30.7.92
 #+kcl (load "exp-nn-scan-calc" :verbose nil)
; inserted 23.8.92
; letzlich kann jedes lisp jede der beiden Dateien laden
; f"ur kcl ergibt sich aber ein gewisser Effizienzgewinn,
; der das etwas Statische des Ansatzes in exp-nn-scan-calc ausgleicht
 #-kcl (load "nn-scan-calc" :verbose nil)
 ; inserted 23.8.92
; changed to comment 7.5.92 uncommented 30.7.92
; two lines removed 30.7.92
(let ((scan-dir *default-pathname-defaults*))
  (defun load-scan-calc-extras ()
    (format t "loading scan-calc-extras...~%")
    (let ((*default-pathname-defaults* scan-dir))
      (load "nn-extra-patch" :verbose nil)
      #+kcl (terpri)
      (load "nn-scan-calc-extras" :verbose nil)
      #+kcl (terpri)
    )
    (format t "done~%")
  )
)
; inserted 23.8.92
;(mapc #'(lambda (ai) (load ai :verbose nil) ; (princ ".") (force-output)
;        )
;        ; changed and reformatted 23.7.92
;  '("nn-scan-calc")
;)
; uncommented 7.5.92 changed to comment 30.7.92 
;(let ((*redefinition-action* nil))
;  (load "nn-scan-patch" :verbose nil) (princ ".") (force-output)
;)
; inserted 1.3.1992
; uncommented 19.7.92 da nn-scan-patch jetzt in nn-scan-calc integriert ist
(format t "done~%")
(format t "You are using the scanner-generator v3.0.3 from 92/08/23.~%")
                                               ; changed 23.8.92 war v3.0.2 from 92/08/16.~%")
                                               ; comments corrected 21.8.92
                                               ; changed 17.8.92 war v3.0.1 from 92/08/15.~%")
                                               ; changed 15.8.92 war v3.0 from 92/07/30.~%")
                                               ; changed 30.7.92 war from 92/07/27
                                               ; changed 27.7.92 war from 92/07/22
                                               ; changed 22.7.92 war 92/07/19
                                               ; changed 19.7.92 war 92/05/05 with patches from 92/05/07 
                                               ; changed 5.5.92 was 92/01/22
                                                                 ; inserted 7.5.92
#-kcl (use-package 'scanner-generator)
; #-kcl inserted 17.8.92 wegen kcl-Problemen
; new file-version 22.1.1992
