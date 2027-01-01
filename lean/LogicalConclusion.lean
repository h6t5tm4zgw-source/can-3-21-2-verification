import Lean
set_option maxHeartbeats 0
namespace CANRelease

/-- A binary array with labelled rows and columns. Repeated rows are permitted. -/
abbrev Matrix (n k : Nat) := Fin n → Fin k → Bool

/-- Strength-three covering: every choice of three distinct columns realizes all eight patterns. -/
def IsCA {n k : Nat} (A : Matrix n k) : Prop :=
  ∀ a b c : Fin k, a ≠ b → a ≠ c → b ≠ c →
  ∀ x y z : Bool, ∃ r : Fin n, A r a = x ∧ A r b = y ∧ A r c = z

def ExistsCA (n k : Nat) : Prop := ∃ A : Matrix n k, IsCA A

def Minimum19 (k : Nat) : Prop :=
  ExistsCA 19 k ∧ ∀ n : Nat, ExistsCA n k → 19 ≤ n

/-- Deleting columns preserves strength three. -/
theorem restrictColumns {n k l : Nat} (h : l ≤ k) :
    ExistsCA n k → ExistsCA n l := by
  rintro ⟨A, hA⟩
  let f : Fin l → Fin k := fun c => ⟨c.val, Nat.lt_of_lt_of_le c.isLt h⟩
  have hinj : Function.Injective f := by
    intro x y hxy
    apply Fin.ext
    exact congrArg (fun z : Fin k => z.val) hxy
  refine ⟨fun r c => A r (f c), ?_⟩
  intro a b c hab hac hbc x y z
  apply hA
  · exact fun e => hab (hinj e)
  · exact fun e => hac (hinj e)
  · exact fun e => hbc (hinj e)

/-- Adding duplicate rows preserves strength three, provided there is a row to duplicate. -/
theorem duplicateRows {n m k : Nat} (hn : 0 < n) (h : n ≤ m) :
    ExistsCA n k → ExistsCA m k := by
  rintro ⟨A, hA⟩
  let f : Fin m → Fin n := fun r =>
    if hr : r.val < n then ⟨r.val,hr⟩ else ⟨0,hn⟩
  refine ⟨fun r c => A (f r) c, ?_⟩
  intro a b c hab hac hbc x y z
  obtain ⟨r,hr⟩ := hA a b c hab hac hbc x y z
  let rr : Fin m := ⟨r.val, Nat.lt_of_lt_of_le r.isLt h⟩
  refine ⟨rr, ?_⟩
  have hf : f rr = r := by
    unfold f rr
    simp [r.isLt]
  simpa only [hf] using hr

theorem nonemptyRows21 {n : Nat} : ExistsCA n 21 → 0 < n := by
  rintro ⟨A,hA⟩
  obtain ⟨r,_⟩ := hA ⟨0,by decide⟩ ⟨1,by decide⟩ ⟨2,by decide⟩
    (by decide) (by decide) (by decide) false false false
  exact Nat.zero_lt_of_lt r.isLt

/-- The finite-search result no 18-by-21 CA suffices for all smaller sizes.
    The lower bound is an explicit premise; this theorem does not certify the C++ search. -/
theorem lower21 (no18 : ¬ ExistsCA 18 21) {n : Nat} (e : ExistsCA n 21) :
    19 ≤ n := by
  by_cases hn : n ≤ 18
  · exact False.elim (no18 (duplicateRows (nonemptyRows21 e) hn e))
  · omega

/-- Conditional final logical composition. The two evidence obligations remain explicit:
    an upper witness and a kernel-verified nonexistence theorem. -/
theorem minimaFromEvidence (no18 : ¬ ExistsCA 18 21) (upper22 : ExistsCA 19 22) :
    Minimum19 21 ∧ Minimum19 22 := by
  refine ⟨⟨restrictColumns (by decide) upper22, fun n e => lower21 no18 e⟩,
    ⟨upper22, ?_⟩⟩
  intro n e
  exact lower21 no18 (restrictColumns (by decide) e)

#print axioms restrictColumns
#print axioms duplicateRows
#print axioms nonemptyRows21
#print axioms lower21
#print axioms minimaFromEvidence
end CANRelease
