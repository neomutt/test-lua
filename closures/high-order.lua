function multiplyBy(factor)
	return function(x)
		return x * factor
	end
end

double = multiplyBy(2)
triple = multiplyBy(3)
-- prints 10
print(double(5))
-- prints 15
print(triple(5))
