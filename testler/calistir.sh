#!/bin/sh
# testler/*.tc dosyalarini derler, ciktiyi *.beklenen ile karsilastirir.
gecen=0; kalan=0
for t in testler/*.tc; do
    ad="${t%.tc}"
    if ./bin/tc "$t" >/dev/null && "./$ad" | diff -q - "$ad.beklenen" >/dev/null; then
        echo "GECTI  $ad"; gecen=$((gecen+1))
    else
        echo "KALDI  $ad"; kalan=$((kalan+1))
    fi
done
echo "$gecen gecti, $kalan kaldi"
[ "$kalan" -eq 0 ]
