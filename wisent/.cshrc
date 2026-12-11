set path=($HOME/bin \
          $path \
          .)

setenv MANPATH $HOME/man:$MANPATH

setenv PGPPATH $HOME/pgp

#fuer eigene Text-Stile etc.
#setenv MFINPUTS $HOME/MF/inputs:
#setenv BIBINPUTS $HOME/TeX/lib:
#setenv TEXINPUTS $HOME/TeX/macros:
#setenv TEXCONFIG $HOME/TeX/lib:


set history=100 savehist=0

if ($?prompt) then
        if ($?tcsh) then
                set prompt="`whoami`@`hostname`  (%/) [%h] "
        else
                set prompt="`whoami`@`hostname` [\!] "
        endif
endif
alias   back    'set back=$old; set old=$cwd; cd $back; unset back; dirs'
alias   cd      'set old=$cwd; chdir \!*'
alias   dir     'ls -alsg | more'
alias   h       history
alias   cmucl   ~lisp/bin/cmucl
unset autologout

#setenv PAGER /opt/gnu/bin/less

alias ll 'ls -la'
alias ls 'ls -F'
alias lsp 'ls -d .??*'
alias rm 'rm -i'
alias xm 'xmag -mag 2 -geometry 400x400+0+0'
