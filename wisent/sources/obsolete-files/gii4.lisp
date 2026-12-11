(in-package 'gii)

; gii (v3.0) a replacement for the original gii  

(provide 'gii)

(provide 'gii4)  

(export '(prepare-input input-left1 input-first1 input-pop1 input-act-str  
          get-input-act-str get-input-set-back-val set-input-back close-input
          input-act-line input-act-pos input-act-line-nr with-input-from 
          input-act-line-start
         )
)

(defstruct inp-kennung
  (kennung 0 :type integer) ; 0 f"ur string-verwalter 1 stream-verwalter
)

(defstruct inp-block
  (file-pos-after 0 :type integer) ; file-pos nach Ende String
  (line-nr 1 :type integer)        ; line-Nr
  (string-length 0 :type integer)  ; Laenge String
  (string "" :type string)         ; String
  (next nil :type (or null inp-block))  ; naechster Input-Block
)

(defstruct (inp-state (:include inp-kennung))
  (local-pos 0 :type integer)                   ; Pos in aktuellem Block
  (act-block nil :type (or null inp-block))     ; Aktueller Input-Block
  (start-local-pos 0 :type integer)             ; lokale Pos start akt. String
  (start-block nil :type (or null inp-block))   ; Start Input-Block
  (obj nil :type (or null stream))              ; Stream
)

(defstruct (str-inp-state (:include inp-kennung))
  (pos 0 :type integer)             ; aktuelle Pos
  (start 0 :type integer)           ; Start aktueller String
  (string "" :type string)          ; aktueller String
  (end 0 :type integer)             ; Ende String
  (act-line-nr 0 :type integer)     ; akt. Zeilennr.
  (act-line-start 0 :type integer)  ; Start akt. Zeile
)

(defun prepare-input (inp-obj &aux inp-state hv1)
  (ctypecase inp-obj
    (string 
      (make-str-inp-state
        :pos 0 :start 0 :string inp-obj
        :end (length inp-obj) :act-line-nr 1
        :act-line-start 0 :kennung 0
      )
    )
    ((or pathname symbol)
      (setq inp-state
        (make-inp-state
          :obj (open inp-obj :direction :input)
          :start-local-pos 0 :local-pos 0 :kennung 1
        )
      )
      (setq hv1
        (make-inp-block
          :string
            (if (peek-char nil (inp-state-obj inp-state) nil nil)
              (read-line (inp-state-obj inp-state))
              ""
            )
          :line-nr 1 :next nil
        )
      )
      (setf (inp-block-file-pos-after hv1) (file-position (inp-state-obj inp-state)))
      (setf (inp-block-string-length hv1) (length (inp-block-string hv1)))
      (setf (inp-state-act-block inp-state) hv1)
      (setf (inp-state-start-block inp-state) hv1)
      inp-state
    )
    (stream
      (setq inp-state
        (make-inp-state
          :obj inp-obj :start-local-pos 0 :local-pos 0 :kennung 2
        )
      )
      (setq hv1
        (make-inp-block
          :string
            (if (peek-char nil (inp-state-obj inp-state) nil nil)
              (read-line (inp-state-obj inp-state))
              ""
            )
          :line-nr 1 :next nil
        )
      )
      (setf (inp-block-string-length hv1) (length (inp-block-string hv1)))
      (setf (inp-block-file-pos-after hv1) (1+ (inp-block-string-length hv1)))
      (setf (inp-state-act-block inp-state) hv1)
      (setf (inp-state-start-block inp-state) hv1)
      inp-state
    )
  )
)

(defun input-left1 (inp-state)
  (ccase (inp-kennung-kennung inp-state)
    (0
      (< (str-inp-state-pos inp-state) (str-inp-state-end inp-state))
    )
    (1
      (or (< (inp-state-local-pos inp-state)
             (inp-block-string-length (inp-state-act-block inp-state))
          )
          (inp-block-next (inp-state-act-block inp-state))
          (peek-char nil (inp-state-obj inp-state) nil nil)
      )
    )
    (2
      (or (< (inp-state-local-pos inp-state)
             (inp-block-string-length (inp-state-act-block inp-state))
          )
          (inp-block-next (inp-state-act-block inp-state))
          (listen (inp-state-obj inp-state))
      )
    )
  )
)

(defun input-first1 (inp-state)
  (ccase (inp-kennung-kennung inp-state)
    (0
      (char (str-inp-state-string inp-state)
            (str-inp-state-pos inp-state)
      )
    )
    ((1 2) 
      (if (< (inp-state-local-pos inp-state)
             (inp-block-string-length (inp-state-act-block inp-state))
          )
        (char (inp-block-string (inp-state-act-block inp-state))
              (inp-state-local-pos inp-state)
        )
        (progn (or (inp-block-next (inp-state-act-block inp-state))
                   (peek-char nil (inp-state-obj inp-state))
               )
               #\Newline
        )
      )
    )
  )
)

(defun nachlesen (inp-state &aux hv1)
  (if (inp-block-next (inp-state-act-block inp-state))
    (setf (inp-state-act-block inp-state)
          (inp-block-next (inp-state-act-block inp-state))
    )
    (progn
      (file-position (inp-state-obj inp-state)
                     (inp-block-file-pos-after (inp-state-act-block inp-state))
      )
      (peek-char nil (inp-state-obj inp-state))
      (setq hv1
        (make-inp-block
          :string (read-line (inp-state-obj inp-state))
          :line-nr (1+ (inp-block-line-nr (inp-state-act-block inp-state)))
          :next nil
        )
      )
      (setf (inp-block-file-pos-after hv1) (file-position (inp-state-obj inp-state)))
      (setf (inp-block-string-length hv1) (length (inp-block-string hv1)))
      (setf (inp-block-next (inp-state-act-block inp-state)) hv1)
      (setf (inp-state-act-block inp-state) hv1)
    )
  )
  (setf (inp-state-local-pos inp-state) 0)
)

(defun nachlesen1 (inp-state &aux hv1)
  (if (inp-block-next (inp-state-act-block inp-state))
    (setf (inp-state-act-block inp-state)
          (inp-block-next (inp-state-act-block inp-state))
    )
    (progn
      (peek-char nil (inp-state-obj inp-state))
      (setq hv1
        (make-inp-block
          :string (read-line (inp-state-obj inp-state))
          :line-nr (1+ (inp-block-line-nr (inp-state-act-block inp-state)))
          :next nil
        )
      )
      (setf (inp-block-string-length hv1) (length (inp-block-string hv1)))
      (setf (inp-block-file-pos-after hv1)
        (+ 1 (inp-block-string-length hv1)
           (inp-block-file-pos-after (inp-state-act-block inp-state))
        )
      )
      (setf (inp-block-next (inp-state-act-block inp-state)) hv1)
      (setf (inp-state-act-block inp-state) hv1)
    )
  )
  (setf (inp-state-local-pos inp-state) 0)
)

(defun input-pop1 (inp-state &aux hv)
  (setq hv (input-first1 inp-state))
  (ccase (inp-kennung-kennung inp-state)
    (0
      (incf (str-inp-state-pos inp-state))
      (when (char= hv #\Newline)
        (setf (str-inp-state-act-line-start inp-state)
              (str-inp-state-pos inp-state)
        )
        (incf (str-inp-state-act-line-nr inp-state))
      )           
    )
    (1 
      (if (= (inp-state-local-pos inp-state)
             (inp-block-string-length (inp-state-act-block inp-state))
          )
        (nachlesen inp-state)
        (incf (inp-state-local-pos inp-state))
      )
    )
    (2 
      (if (= (inp-state-local-pos inp-state)
             (inp-block-string-length (inp-state-act-block inp-state))
          )
        (nachlesen1 inp-state)
        (incf (inp-state-local-pos inp-state))
      )
    )
  )
  hv
)

(defun input-act-line (inp-state &aux hv)
  (ccase (inp-kennung-kennung inp-state) 
    (0
      (if (setq hv
            (position #\newline
                      (str-inp-state-string inp-state)
                      :start (str-inp-state-act-line-start inp-state)
                      :test #'char=
            )
          )
          (subseq (str-inp-state-string inp-state)
                  (str-inp-state-act-line-start inp-state)
                  hv
          )
          (subseq (str-inp-state-string inp-state)
                  (str-inp-state-act-line-start inp-state)
          )
      )
    )
    ((1 2) (inp-block-string (inp-state-act-block inp-state)))
  )
)

(defun input-act-line-nr (inp-state)
  (ccase (inp-kennung-kennung inp-state)
    (0 (str-inp-state-act-line-nr inp-state))
    ((1 2) (inp-block-line-nr (inp-state-act-block inp-state)))
  )
)

(defun input-act-line-start (inp-state)
  (ccase (inp-kennung-kennung inp-state)
    (0 (str-inp-state-act-line-start inp-state))
    ((1 2)
       (- (inp-block-file-pos-after (inp-state-act-block inp-state))
          (inp-block-string-length (inp-state-act-block inp-state)) 1
       )
    )
  )
)

(defun input-act-pos (inp-state)
  (ccase (inp-kennung-kennung inp-state)
    (0 (str-inp-state-pos inp-state))
    ((1 2) (+ (input-act-line-start inp-state) (inp-state-local-pos inp-state)))
  )
)

(defun input-act-str (inp-state &aux hv1 (hv nil))
  (ccase (inp-kennung-kennung inp-state)
    (0 (subseq (str-inp-state-string inp-state)
                           (str-inp-state-start inp-state)
                           (str-inp-state-pos inp-state)
                   )
    )
    ((1 2)
      (if (eq (inp-state-act-block inp-state) (inp-state-start-block inp-state))
        (subseq (input-act-line inp-state)
                (inp-state-start-local-pos inp-state)
                (inp-state-local-pos inp-state)
        )
        (progn 
          (push (subseq (inp-block-string (inp-state-start-block inp-state))
                        (inp-state-start-local-pos inp-state)
                )
                hv
          )
          (setq hv1 (inp-block-next (inp-state-start-block inp-state)))
          (loop
            (push "
" hv)
            (when (eq hv1 (inp-state-act-block inp-state)) (return))
            (push (inp-block-string hv1) hv)
            (setq hv1 (inp-block-next hv1))
          )
          (push (subseq (inp-block-string hv1)
                        0
                        (inp-state-local-pos inp-state)
                )
                hv
          )
          (apply #'concatenate 'string (nreverse hv))
        )
      )
    )
  )
)

(defun get-input-act-str (inp-state)
  (prog1
    (input-act-str inp-state)
    (ccase (inp-kennung-kennung inp-state)
      (0
        (setf (str-inp-state-start inp-state) (str-inp-state-pos inp-state))
      )
      ((1 2)
        (setf (inp-state-start-block inp-state) (inp-state-act-block inp-state)
              (inp-state-start-local-pos inp-state) (inp-state-local-pos inp-state)
        )
      )
    )
  )
)

;(defun get-input-set-back-val (inp-state)
;  (ccase (inp-kennung-kennung inp-state)
;    (0 (copy-str-inp-state inp-state))
;    ((1 2) (copy-inp-state inp-state))
;  )
;)

;(defmacro set-input-back (inp-state set-back-val)
;  `(setq ,inp-state ,set-back-val)
;)

(defun get-input-set-back-val (inp-state)
  (ccase (inp-kennung-kennung inp-state)
    (0
      (list (str-inp-state-pos inp-state)
            (str-inp-state-start inp-state)
            (str-inp-state-act-line-nr inp-state)
            (str-inp-state-act-line-start inp-state)
      )
    )
    ((1 2)
      (list (inp-state-local-pos inp-state)
            (inp-state-act-block inp-state)
            (inp-state-start-local-pos inp-state)
             ; corrected 25.8.92
            (inp-state-start-block inp-state)
      )
    )
  )
)

(defun set-input-back (inp-state set-back-val)
  (ccase (inp-kennung-kennung inp-state)
    (0
      (setf (str-inp-state-pos inp-state) (first set-back-val)
            (str-inp-state-start inp-state) (second set-back-val)
            (str-inp-state-act-line-nr inp-state) (third set-back-val)
            (str-inp-state-act-line-start inp-state) (fourth set-back-val)
      )
    )
    (1
      (setf (inp-state-local-pos inp-state) (first set-back-val)
            (inp-state-act-block inp-state) (second set-back-val)
            (inp-state-start-local-pos inp-state) (third set-back-val)
             ; corrected 25.8.92
            (inp-state-start-block inp-state) (fourth set-back-val)
      )
      (file-position
        (inp-state-obj inp-state)
        (inp-block-file-pos-after (inp-state-act-block inp-state))
      )
    )
    (2
      (setf (inp-state-local-pos inp-state) (first set-back-val)
            (inp-state-act-block inp-state) (second set-back-val)
            (inp-state-local-pos inp-state) (third set-back-val)
            (inp-state-start-block inp-state) (fourth set-back-val)
      )
    )
  )
)       

(defun close-input (inp-state)
  (ccase (inp-kennung-kennung inp-state)
    ((0 2))
    (1 (close (inp-state-obj inp-state)))
  )
)

(defmacro with-input-from ((ai inp-obj) &body body)
  `(unwind-protect
     (progn (setq ,ai (prepare-input ,inp-obj)) ,@body)
     (close-input ,ai)
   ) 
)
