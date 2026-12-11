(in-package 'fast-parser)

(provide "scpa-general-tools")

;(defmacro tpush (action actions)
;  `(progn 
;     (format t "pushing ~a to ~a~%" ,action ,actions)
;     (push ,action ,actions)
;   )
;)

(defun n_menue-auswahl (list &optional (thema ""))
  "gibt ein Menue aus, aus dem ausgewaehlt werden kann.
Diese Funktion benoetigt keine window-Oberflaeche"
; docu-string reformatted 14.7.92
  (format t "~a~%~%" thema)
  (let ((count 0) nr)
    (dolist (ai list)
      (format t "   ~a   " count) (lst_or_atomprinc ai) (terpri) 
      (incf count)
    )
    (terpri) 
    (loop
      (princ "You have chosen number ") (setq nr (read)) 
      (when (and (integerp nr) (< nr (length list)) (>= nr 0))
        (return nr)
      )                                                  
      (format t "~a is not a correct answer.
Please answer with an integer between 0 and ~a.~%" nr (1- (length list))
      )
    ) 
  )
)
; original version from 25.5.1988 from /madlener/rrl/dok-sys/interface1
; new version 13.7.92

(defun lst_or_atomprinc (arg)
   "schreibt die Atome einer Liste oder ein Atom" 
   (if (listp arg)
       (dolist (aj arg) (princ aj) (princ " "))
       (princ arg)
   ) 
)
; from /madlener/rrl/dok-sys/interface1
; original version from 25.5.1988
; new version 13.7.92

(defmacro act1 (mess-before mess-after fn &rest args)
  `(progn (format t ,mess-before) (setq ln (,fn ln ,@args)) (format t ,mess-after))
)
; moved here from fast-p-test 15.7.92

(defmacro opt-val (var &optional val)
  `(if (boundp ',var) ,var ,val)
)
; new 5.4.1991
; first moved 6.4.1991
; moved here from fast-p-grammar 15.7.92

(defun ext-car (obj)
  (if (consp obj) (car obj) obj)
) 
; new 8.5.1991
; moved here from fast-p-run 15.7.92

(defun charlist-to-string (charlist)
  "wandelt eine Liste von Characterliteralen in einen String"
  (let ((hv (make-string (length charlist))) (count 0))
    (dolist (ai charlist hv)
      (setf (aref hv count) ai)
      (incf count)
    )  
  ) 
)
;new 8.4.1991
; moved here from fast-p-grammar-trans 15.7.92

#+lucid
(defun compile-object (object &optional (local nil))
  (if (compiled-function-p object)             ; changed 30.7.92 war t
    object
    (let ((hv (system::source-code object)))
               ; changed 31.7.92 war system:source-code
               ; in Lucid CL 3.* nicht mehr extern
      (if (symbolp object)
        (if (fboundp object)
          (if (compiled-function-p (symbol-function object))
            object
            (if hv
              (if local
                (compile nil hv)
                (progn (compile object) object)
              )
              (progn (warn "There is no source-code for ~a." object) object)
            )
          )
          (progn (warn "~a has no global function definition." object) object)
        )
        (compile nil hv)
        ; optimiert 16.8.92
      )
    )
  )
)
; new 8.7.92
; ACHTUNG: lucid spezifisch
; new version 15.7.92
; moved here from fast-p-grammar-support 15.7.92

#+kcl
(defun compile-object (object &optional (local nil))
  (if (compiled-function-p object)
    object
    (let ()
      (if (symbolp object)
        (if (fboundp object)
          (if (compiled-function-p (symbol-function object))
            object
            (if local
              (if (symbol-function object)
                (compile-local (symbol-function object))
                (progn (warn "There is no source-code for ~a." object) object)
              )
              (progn (compile object) object)
            )
          )
          (progn (warn "~a has no global function definition." object) object)
        )
        (compile-local object)
        ; optimiert 16.8.92
      )
    )
  )
)
; kcl-version 14.8.92

#-(or kcl lucid)
(defun compile-object (object &optional (local nil))
  (if #-cmu (compiled-function-p object) #+cmu nil
    object
    (let ()
      (if (symbolp object)
        (if (fboundp object)
          (if #-cmu (compiled-function-p (symbol-function object)) #+cmu nil
            object
            (if local
              (if (symbol-function object)
                (compile nil (symbol-function object))
                (progn (warn "There is no source-code for ~a." object) object)
              )
              (progn (compile object) object)
            )
          )
          (progn (warn "~a has no global function definition." object) object)
        )
        (compile nil object)
        ; optimiert 16.8.92
      )
    )
  )
)
; vorl"aufig 15.8.92
; Erg"anzungen f"ur cmu 16.8.92

#+kcl
(defun compile-local (object)
  (if (listp object)
   (progn
    (case (first object)
      (LAMBDA-CLOSURE
        #-sparc
        (when (or (second object) (third object) (fourth object))
          (warn "compile-local>> found nonempty environment in~%~a." object)
          (unless (y-or-n-p "Do you want to compile it anyway?")
            (return-from compile-local object)
          )
        )
        ; #-sparc inserted 17.8.92 wegen dubioser Probleme unter sparc kcl
        (setq object (cons 'lambda (cddddr object)))
      )
      (LAMBDA-BLOCK
        (setq object (cons 'lambda (cddr object)))
      )
      (LAMBDA-BLOCK-CLOSURE
        (when (or (second object) (third object) (fourth object) (fifth object))
          (warn "compile-local>> found nonempty environment in~%~a." object)
          (unless (y-or-n-p "Do you want to compile it anyway?")
            (return-from compile-local object)
          )
        )
        (setq object (cons 'lambda (nthcdr 5 object)))
      )
      (SPECIAL (warn "compile-local>> can't compile a special-form")
               (return-from compile-local object)
      )
    )
    (compile nil object)
   )
   (progn (warn "~a is not compilable" object) object)
  )
)
; new version 15.8.92
; new 14.8.92

(defmacro compile-in-place (place &optional (local nil))
                                                   ; changed 30.7.92 war t
  `(setf ,place (compile-object ,place ,local))
)
; new 8. & 15.7.92
; moved here from fast-p-grammar-support 15.7.92

(defmacro compile-to-place (place object &optional (local nil))
  `(setf ,place (compile-object ,object ,local))
)
; new 14.8.92

(defun get-from-index (index obj)
  "liefert den Wert zum Index index im Objekt obj"
  ; comment corrected 23.7.92
  (ctypecase obj
   ; changed 23.7.92 war typecase
     (vector (and (integerp index) (< index (length obj)) (svref obj index)))
     (list (cdr (assoc index obj)))
     (hash-table (gethash index obj))
  )
)
; new 14. & 15.7.92
; moved here from for-vector-fn-tab 15.7.92

(defmacro multi-do ((ai obj &optional (erg nil)) &rest body)
  (let ((my-obj (gensym)) (my-fn (gensym)) (key (gensym)))
    `(let ((,my-obj ,obj))
       (flet ((,my-fn (,ai) ,@body))
         (ctypecase ,my-obj
           (vector 
             (dotimes (,ai (length ,my-obj) ,erg) (,my-fn (svref ,my-obj ,ai)))
           )
           (list (dolist (,ai ,my-obj ,erg) (,my-fn ,ai)))
           (hash-table 
             (maphash 
               #'(lambda (,key ,ai) (declare (ignore ,key)) (,my-fn ,ai))
               ,my-obj
             ) ; reformatted 11.8.92
             ,erg
           )
         )
       )
     )
  )
)
; moved here from for-vector-fn-tab 15.7.92
; new version 23.7.92
; wird zur Zeit nicht benutzt

(defmacro multi-do1 ((key val obj &optional (erg nil)) &rest body)
  (let ((my-obj (gensym)) (my-fn (gensym)))
    `(let ((,my-obj ,obj))
       (flet ((,my-fn (,key ,val) ,@body))
         (ctypecase ,my-obj
           (vector 
             (dotimes (,key (length ,my-obj) ,erg) (,my-fn ,key (svref ,my-obj ,key)))
           )
           (list 
             (let ((,key 0))
               (dolist (,val ,my-obj ,erg) (,my-fn ,key ,val) (incf ,key))
             )
             ; changed 11.8.92 war:
             ; (setq ,key 0)
             ; (dolist (,val ,my-obj ,erg) (,my-fn ,key ,val) (incf ,key))
           )
           (hash-table (maphash #',my-fn ,my-obj) ,erg)
         )
       )
     )
  )
)
; new 23.7.92
; wird zur Zeit nicht benutzt

(defun vector-to-a-list (vector &aux (erg nil))
  (if (vectorp vector)
    (dotimes (ai (length vector) (nreverse erg))
      (push (cons ai (svref vector ai)) erg)
    )
    (error "~a is'nt a vector." vector)
  )
)
; new 15.7.92
; new name 16.7.92 was vector-to-list

;(defun vector-to-list (vector &aux (erg nil))
;  (if (vectorp vector)
;    (dotimes (ai (length vector) (nreverse erg))
;      (push (svref vector ai) erg)
;    )
;    (error "~a is'nt a vector." vector)
;  )
;)
; new 16.7.92
;
;oder
;
;(defun all-to-list (vector &aux (erg nil))
;  (multi-do (ai obj (nreverse erg)) (push ai erg))
;)
; new 23.7.92
;
;(defun all-to-a-list (vector &aux (erg nil))
;  (multi-do1 (key val obj (nreverse erg)) (push (cons key val) erg))
;)
; new 23.7.92

(defun inhash (key hash-tab)
  (multiple-value-bind (val found)
    (gethash key hash-tab)
    (declare (ignore val))
    found
  )
)
; new 12.8.92
; moved here from fast-p-grammar-support-patch1

(defun empty-tab? (hash-tab)
  (zerop (hash-table-count hash-tab))
)
; new 12.8.92
; moved here from fast-p-grammar-support-patch1





