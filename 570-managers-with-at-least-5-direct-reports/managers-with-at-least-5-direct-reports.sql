# Write your MySQL query statement below
select e.name
from 
employee as e
left join
employee as m
on e.id = m.managerId
group by e.id
having count(e.id) >= 5;