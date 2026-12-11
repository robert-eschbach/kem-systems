(in-package 'fast-parser)

#-clisp(require "keyword-grammar")

(provide "grammar-keyword-functions")

(export '(add-grammar-keyword-class add-to-grammar-keyword-class
          delete-from-grammar-keyword-class delete-grammar-keyword-class
          get-grammar-keyword-class set-grammar-keywords
          delete-grammar-keywords add-grammar-keywords get-grammar-keywords
          set-grammar-keyword-trans-tab get-grammar-keyword-trans-tab
         )
)    

(defun add-grammar-keyword-class (class keywords grammar &aux (foreign-keywords nil) hv)
  (if (symbolp class)
    (multiple-value-bind (val found)
      (gethash class (grammar-keyword-classes grammar))
      (when found
        (setq foreign-keywords (calc-foreign-keywords grammar))
      )
      (setq hv
        (setf (gethash class (grammar-keyword-classes grammar))
              keywords
        )
      )
      (if found
        (progn
          (warn "replacing keyword-class ~a (keywords: ~a) with keywords: ~a." 
            class val keywords
          )
          (recalc-grammar-keywords grammar foreign-keywords)
        )
        (progn 
          (setf (grammar-keywords grammar)
                (union keywords (grammar-keywords grammar))
          )
        )
      )
      hv
    )
    (error "add-keyword-class>> ~a is'nt a symbol." class)
  )
)

(defun recalc-grammar-keywords (grammar foreign-keywords)
  (setf (grammar-keywords grammar) nil)
  (maphash #'(lambda (key val)
               (declare (ignore key))
               (setf (grammar-keywords grammar)
                 (union val (grammar-keywords grammar))
               )
             )
           (grammar-keyword-classes grammar)
  )
  (setf (grammar-keywords grammar)
    (union foreign-keywords (grammar-keywords grammar))
  )
)

(defun calc-foreign-keywords (grammar &optional to-delete &aux erg)
  (maphash #'(lambda (key val)
               (declare (ignore key))
               (setq erg (union val erg))
             )
           (grammar-keyword-classes grammar)
  )
  (set-difference (set-difference (grammar-keywords grammar) erg) to-delete)
)

(defun add-to-grammar-keyword-class (class keywords grammar)
  (if (symbolp class)
    (multiple-value-bind (val found)
      (gethash class (grammar-keyword-classes grammar))
      (setq val
        (setf (gethash class (grammar-keyword-classes grammar))
              (union keywords val)
        )
      )
      (setf (grammar-keywords grammar)
            (union val (grammar-keywords grammar))
      )
      (unless found (format t "installing keyword-class ~a." class))
      val
    )
    (error "add-keyword-class>> ~a is'nt a symbol." class)
  )
)

(defun delete-from-grammar-keyword-class (class keywords grammar &aux foreign-keywords)
    (multiple-value-bind (val found)
      (gethash class (grammar-keyword-classes grammar))
      (setq foreign-keywords (calc-foreign-keywords grammar))
      (if found
        (setq val
          (setf (gethash class (grammar-keyword-classes grammar))
            (set-difference val keywords)
          )
        )
        (warn "keyword-class ~a does not exist." class)
      )
      (recalc-grammar-keywords grammar foreign-keywords)
      val
    )
)

(defun delete-grammar-keyword-class (class grammar &aux foreign-keywords)
    (unless (symbolp class)
      (warn "delete-keyword-class>> ~a is'nt a symbol." class)
    )
    (multiple-value-bind (val found)
      (gethash class (grammar-keyword-classes grammar))
      (declare (ignore val))
      (if found
        (progn
          (setq foreign-keywords (calc-foreign-keywords grammar))
          (remhash class (grammar-keyword-classes grammar))
          (recalc-grammar-keywords grammar foreign-keywords)
          nil
        )
        (warn "keyword-class ~a does not exist." class)
      )
    )
)

(defun get-grammar-keyword-class (class grammar)
    (multiple-value-bind (val found)
      (gethash class (grammar-keyword-classes grammar))
      (if found
        val
        (warn "keyword-class ~a does not exist." class)
      )
    )
)  

(defun set-grammar-keywords (grammar keywords)
  (maphash #'(lambda (key val)
               (setf (gethash key (grammar-keyword-classes grammar))
                 (intersection val keywords)
               )
             )
           (grammar-keyword-classes grammar)
  )
  (setf (grammar-keywords grammar) keywords)
)

(defun delete-grammar-keywords (keywords grammar)
  (maphash #'(lambda (key val)
               (setf (gethash key (grammar-keyword-classes grammar))
                 (set-difference val keywords)
               )
             )
           (grammar-keyword-classes grammar)
  )
  (setf (grammar-keywords grammar)
        (set-difference (grammar-keywords grammar) keywords)
  )
)  

(defun add-grammar-keywords (keywords grammar)
  (setf (grammar-keywords grammar)
        (union keywords (grammar-keywords grammar))
  )
)

(defun get-grammar-keywords (grammar) 
  (let ((hv (grammar-keywords grammar))) 
    (if (eq hv (grammar-keywords (grammar-checked grammar))) hv 
      (progn (dolist (ai hv)
               (unless (symbolp ai) (error "keyword ~a isn't a symbol" ai))
             ) 
             (unless (subsetp hv (grammar-terminals grammar)) 
               (format t "Adding missing keywords to terminals.~%")
               (setf (grammar-terminals grammar)
                 (union hv (grammar-terminals grammar))
               )
               ; reformatted 14.8.92
             ) 
             (setf (grammar-keywords (grammar-checked grammar)) hv)
      )
    )
  )
)  
; new 8.4.1991

(defun set-grammar-keyword-trans-tab (grammar keyword-trans-tab)
  (setf (grammar-keyword-trans-tab grammar) keyword-trans-tab)
)

(defun get-grammar-keyword-trans-tab (grammar)
  (let ((hv (grammar-keyword-trans-tab grammar)) (flag nil)) 
    (if (eq hv (grammar-keyword-trans-tab (grammar-checked grammar))) hv 
      (let ((keywords (get-grammar-keywords grammar)))
                       ; changed 14.8.92 war get-keywords
        (dolist (ai hv)  
          (unless (symbolp (car ai)) 
            (error "left-side ~a of keyword-trans-tab-record ~a isn't a symbol"
                   (car ai) ai
            )
          )
          (unless (symbolp (cdr ai))
            (error "right-side ~a of keyword-trans-tab-record ~a isn't a symbol"
                   (cdr ai) ai
            )
          )
          (unless (member (cdr ai) keywords)
            (if (y-or-n-p (format nil "~a isn't a keyword yet. Add as keyword?" (cdr ai)))
              (setq keywords (push (cdr ai) (grammar-keywords grammar)) flag t)
              (error "abort")
            )
          ) 
        )
        (when flag (get-grammar-keywords grammar))  
        (setf (grammar-keyword-trans-tab (grammar-checked grammar)) hv)
      )
    )
  )
)
; new 8.4.1991   


