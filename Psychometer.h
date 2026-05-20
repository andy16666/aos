/*
 * This program is free software: you can redistribute it and/or modify it 
 * under the terms of the GNU General Public License as published by the 
 * Free Software Foundation, either version 3 of the License, or (at your 
 * option) any later version.
 * 
 * This program is distributed in the hope that it will be useful, but 
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY 
 * or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for 
 * more details.
 * 
 * You should have received a copy of the GNU General Public License along 
 * with this program. If not, see <https://www.gnu.org/licenses/>.
 */
/*
	A simple averaging psychometer. 
	
	Author: Andrew Somerville <andy16666@gmail.com> 
	GitHub: andy16666
*/
#pragma once
#include "Window.h"

namespace AOS
{
	class Psychometer
	{
		private: 
			Window<double> humidities;
			
		public: 
			Psychometer(int numSamples) : humidities( numSamples )
			{
				
			};

			void clear()
			{
				humidities.clear(); 
			}

			void add(double humidity)
			{
				humidities.add(humidity); 
			}

			double getAverage()
			{
				return humidities.getAverage(); 
			}

			bool isPopulated()
			{
				return humidities.isPopulated(); 
			}

			bool isIncreasing()
			{
				return humidities.getAverageChange() > 0; 
			} 

			bool isDecreasing()
			{
				return humidities.getAverageChange() < 0; 
			} 

	}; 
}