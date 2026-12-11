(in-package 'user)

(when (find-symbol "CD" 'system) (error "this lisp has a build-in-cd"))
; koennte evtl. noch verbessert werden

(defvar *CD (truename ""))

(defun cd (str &aux hv)
  (setq hv
      (typecase str
        (string str)
        (symbol (symbol-name str))
        (pathname (namestring str))
        (t (error "~a is not of type (OR PATHNAME STRING SYMBOL)" str))
      )
  )
  (when (not (or (string= hv "") (char= #\/ (char hv (1- (length hv))))))
    (setq hv (concatenate 'string hv "/"))
  )
  (setq *CD
    (truename
      #-kcl (merge-pathnames hv *CD)
      #+kcl (if (or (string= hv "") (not (char= #\/ (char hv 0))))
              (pathname (concatenate 'string (namestring *CD) hv))
              (merge-pathnames hv *CD)
            )
    )
  )
  (setq *default-pathname-defaults* *CD)
  ; eine Alternative w"are:
  ; (setq  *default-pathname-defaults*
  ;   (merge-pathnames *default-pathname-defaults* *CD)
  ; )
  *CD
)

(defun pwd () *CD)

(set-dispatch-macro-character #\# #\P
  #'(lambda (stream subchar arg)
      (declare (ignore subchar arg))
      (merge-pathnames (read stream t nil t) *CD)
    )
)

