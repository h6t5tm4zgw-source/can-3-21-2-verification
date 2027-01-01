import LogicalConclusion
set_option maxHeartbeats 0
set_option maxRecDepth 100000
namespace CANRelease
/-- Source: the CA(19;3,22,2) table credited to Chateauneuf–Kreher doubling,
    reproduced by Christopher Smolen. Here the top row is bit zero. -/
def upperMasks : Array Nat :=
  #[124021,190697,319955,222117,354121,421521,240931,371271,
    435343,469277,246331,398453,334057,201171,299941,169801,
    106129,285987,154183,87183,55581,275003]

def upperWitness : Matrix 19 22 :=
  fun r c => (upperMasks[c.val]!).testBit r.val

def bools : List Bool := [false,true]

def allPatterns (a b c : Fin 22) : Bool :=
  bools.all fun x => bools.all fun y => bools.all fun z =>
    (List.finRange 19).any fun r =>
      (upperWitness r a == x) && (upperWitness r b == y) && (upperWitness r c == z)

def checkColumn (a : Fin 22) : Bool :=
  (List.finRange 22).all fun b => (List.finRange 22).all fun c =>
    if a = b ∨ a = c ∨ b = c then true else allPatterns a b c

theorem allColumnsChecked : (List.finRange 22).all checkColumn = true := by
  decide

theorem upperCovers : IsCA upperWitness := by
  intro a b c hab hac hbc x y z
  have h1 := List.all_eq_true.mp allColumnsChecked a (List.mem_finRange a)
  unfold checkColumn at h1
  have h2 := List.all_eq_true.mp h1 b (List.mem_finRange b)
  have h3 := List.all_eq_true.mp h2 c (List.mem_finRange c)
  simp [hab,hac,hbc] at h3
  unfold allPatterns at h3
  have hx : x ∈ bools := by cases x <;> decide
  have hy : y ∈ bools := by cases y <;> decide
  have hz : z ∈ bools := by cases z <;> decide
  have h4 := List.all_eq_true.mp h3 x hx
  have h5 := List.all_eq_true.mp h4 y hy
  have h6 := List.all_eq_true.mp h5 z hz
  obtain ⟨r,_,hr⟩ := List.any_eq_true.mp h6
  simp only [Bool.and_eq_true, beq_iff_eq] at hr
  exact ⟨r,hr.1.1,hr.1.2,hr.2⟩

theorem upper22 : ExistsCA 19 22 := ⟨upperWitness, upperCovers⟩

theorem conditionalMinimum19 (no18 : ¬ ExistsCA 18 21) :
    Minimum19 21 ∧ Minimum19 22 :=
  minimaFromEvidence no18 upper22

#print axioms upperCovers
#print axioms upper22
#print axioms conditionalMinimum19
end CANRelease
