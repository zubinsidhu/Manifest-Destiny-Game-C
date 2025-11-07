/*
 * Homework 9
 * Zubin Sidhu
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw9.h"

#include <assert.h>
#include <malloc_debug.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/*
 * Build Fort - Takes in a name, whether the fort is overrun, its coordinates,
 * and the pointer to the doubly linked list of forts and creates a new fort
 * at the next position in the list with the arguments as its respective values
 * and setting all other values to NULL
 */

void build_fort(char *fort_name, int overrun, float dist_n, float dist_w,
                fort_t **node) {

  /* Assert name and list are not NULL */

  assert(fort_name != NULL);
  assert(node != NULL);

  /* Assert pointer in list points to NULL */

  assert(*node == NULL);

  /* Assert fort position is within game bounds */

  assert((dist_n >= -100) && (dist_n <= 100));
  assert((dist_w >= -20) && (dist_w <= 280));

  fort_t *new_fort = (fort_t *)malloc(sizeof(fort_t));
  assert(new_fort != NULL);

  char *copy = malloc(strlen(fort_name) + 1);
  assert(copy != NULL);
  strcpy(copy, fort_name);

  new_fort->name = copy;
  new_fort->overrun_by_bandits = overrun;
  new_fort->distance_north = dist_n;
  new_fort->distance_west = dist_w;
  new_fort->resource_list = NULL;
  new_fort->covered_wagon_list = NULL;
  new_fort->next_fort = NULL;
  new_fort->prev_fort = NULL;

  *node = new_fort;
  printf("DEBUG::Fort %s Created\n", new_fort->name);
} /* build_fort() */

/*
 * Chart Fort - Inserts the new fort into the forts list where the fort that is
 * furthest east appear first up to the fort that is furthest west by comparing
 * just the integer value of their west coordinates. If two forts have the same
 * west coordinate, they are sorted by ascending north coordinate. Exact match
 * coordinates are invalid locations.
 */

int chart_fort(fort_t **head_ptr, fort_t *new_fort) {
  assert(head_ptr != NULL);
  assert(new_fort != NULL);
  int new_west = (int)(new_fort->distance_west);
  int new_north = (int)(new_fort->distance_north);
  fort_t *curr = *head_ptr;

  /* Check to make sure there is no fort already in this location */

  while (curr != NULL) {
    if (((int)(curr->distance_west) == new_west) &&
        ((int)(curr->distance_north) == new_north)) {
      return INVALID_LOCATION;
    }
    curr = curr->next_fort;
  }

  /* If fort is first in the list add it as the head node */

  if (*head_ptr == NULL) {
    *head_ptr = new_fort;
    new_fort->prev_fort = NULL;
    new_fort->next_fort = NULL;
    return OK;
  }

  /* Insert new_fort in sorted order */

  curr = *head_ptr;
  while (curr) {
    int curr_west = (int)(curr->distance_west);
    int curr_north = (int)(curr->distance_north);
    if ((new_west < curr_west) || ((new_west == curr_west) &&
        (new_north < curr_north))) {
      new_fort->next_fort = curr;
      new_fort->prev_fort = curr->prev_fort;
      if (curr->prev_fort) {
        curr->prev_fort->next_fort = new_fort;
      }
      else {
        *head_ptr = new_fort;
      }
      curr->prev_fort = new_fort;
      return OK;
    }
    if (curr->next_fort == NULL) {
      curr->next_fort = new_fort;
      new_fort->prev_fort = curr;
      new_fort->next_fort = NULL;
      return OK;
    }
    curr = curr->next_fort;
  }
  return OK;
} /* chart_fort() */

/*
 * Add Resource - Creates and inserts a new resource to the beginning of the
 * specified fort's resource list after ensuring it is a valid resource type
 * and has a positive valued weight
 */

void add_resource(fort_t *fort, enum resource_types_t resource_type,
                  float weight) {
  assert(fort != NULL);
  assert((resource_type >= 0) && (resource_type < sizeof(resource_types_t)));
  assert(weight > 0);

  /* Allocate memory and assign all values for new resource */

  resource_t *new_resource = (resource_t *)malloc(sizeof(resource_t));
  assert(new_resource != NULL);

  new_resource->resource_type = resource_type;
  new_resource->weight = weight;
  new_resource->next_resource = fort->resource_list;
  new_resource->prev_resource = NULL;

  if (fort->resource_list != NULL) {
    fort->resource_list->prev_resource = new_resource;
  }
  fort->resource_list = new_resource;
} /* add_resource() */

/*
 * Construct Wagon - Creates and inserts a new wagon to the list of wagons of
 * the specified fort's wagon list after ensuring there is more than 0 adults,
 * a positive amount of capacity, and the input for children is non-negative
 */

void construct_wagon(char *wagon_name, int adults, int children, float capacity,
                     fort_t *fort) {
  assert(wagon_name != NULL);
  assert(fort != NULL);
  assert(adults > 0);
  assert(capacity > 0);
  assert(children >= 0);

  /* Allocate memory and assign all values for new wagon */

  covered_wagon_t *new_wagon =
  (covered_wagon_t *)malloc(sizeof(covered_wagon_t));
  assert(new_wagon != NULL);

  char *copy = malloc(strlen(wagon_name) + 1);
  assert(copy != NULL);
  strcpy(copy, wagon_name);

  new_wagon->name = copy;
  new_wagon->num_adults = adults;
  new_wagon->num_children = children;
  new_wagon->max_capacity = capacity;
  new_wagon->water_reserves = 0;
  new_wagon->food_reserves = 0;
  new_wagon->medicine_reserves = 0;
  new_wagon->next_covered_wagon = NULL;
  new_wagon->prev_covered_wagon = NULL;

  /*
   * Search through every wagon in the fort's list of wagons and insert the
   * wagon based on alphabetical name
   */

  covered_wagon_t **head = &(fort->covered_wagon_list);
  if ((*head == NULL) || (strcmp(new_wagon->name, (*head)->name) < 0)) {
    new_wagon->next_covered_wagon = *head;
    if (*head) {
      (*head)->prev_covered_wagon = new_wagon;
    }
    *head = new_wagon;
  }
  else {
    covered_wagon_t *curr = *head;
    while ((curr->next_covered_wagon != NULL) &&
           (strcmp(new_wagon->name, curr->next_covered_wagon->name) >= 0)) {
      curr = curr->next_covered_wagon;
    }
    new_wagon->next_covered_wagon = curr->next_covered_wagon;
    if (curr->next_covered_wagon) {
      curr->next_covered_wagon->prev_covered_wagon = new_wagon;
    }
    curr->next_covered_wagon = new_wagon;
    new_wagon->prev_covered_wagon = curr;
  }
} /* construct_wagon() */

/*
 * Collect Resources - Search for a matching wagon in the fort's list of wagons
 * by name. Search through the list of resources the fort has and allocate one
 * of each resource that has the largest weight but won't cause the wagon's
 * weight to exceed its capacity. If a wagon is not in the list NO_SUCH_WAGON
 * and if a resource isn't in the fort, skip adding that resource to the wagon
 */

float collect_resources(fort_t *fort, char *wagon_name) {
  assert(fort != NULL);
  assert(wagon_name != NULL);

  covered_wagon_t *wagon = fort->covered_wagon_list;
  while (wagon) {
    if (strcmp(wagon->name, wagon_name) == 0) {
      break;
    }
    wagon = wagon->next_covered_wagon;
  }
  if (wagon == NULL) {
    return NO_SUCH_WAGON;
  }

  float total_collected = 0;
  for (int r = 0; r < 3; r++) {
    float *reserve_ptr = NULL;
    if (r == WATER) {
      reserve_ptr = &(wagon->water_reserves);
    }
    else if (r == FOOD) {
      reserve_ptr = &(wagon->food_reserves);
    }
    else if (r == MEDICINE) {
      reserve_ptr = &(wagon->medicine_reserves);
    }
    float remaining_capacity = wagon->max_capacity - *reserve_ptr;
    if (remaining_capacity <= 0) {
      continue;
    }
    resource_t *best = NULL;
    resource_t *curr = fort->resource_list;
    while (curr != NULL) {
      if ((curr->resource_type == r) && (curr->weight <= remaining_capacity)) {
        if ((best == NULL) || (curr->weight > best->weight)) {
          best = curr;
        }
      }
      curr = curr->next_resource;
    }
    if (best != NULL) {

      /* Remove best from fort's resource list */

      if (best->prev_resource) {
        best->prev_resource->next_resource = best->next_resource;
      }
      else {
        fort->resource_list = best->next_resource;
      }
      if (best->next_resource) {
        best->next_resource->prev_resource = best->prev_resource;
      }
      *reserve_ptr += best->weight;
      total_collected += best->weight;
      free(best);
    }
  }
  return total_collected;
} /* collect_resources() */

/*
 * Demolish Fort - Frees all allocated memory for the resources, wagons, and
 * fort itself from memory and adjusts all lists to accurately point to the
 * correct previous and next node in the list
 */

void demolish_fort(fort_t **fort_ptr) {
  assert(fort_ptr != NULL);
  assert(*fort_ptr != NULL);

  fort_t *fort = *fort_ptr;

  /* Free the resources associated with the fort */

  resource_t *resource = fort->resource_list;
  while (resource != NULL) {
    //printf("DEGUG::Resource Deleted\n");
    resource_t *next_resource = resource->next_resource;
    free(resource);
    resource = next_resource;
  }

  /* Free the covered wagons associated with the fort */

  covered_wagon_t *wagon = fort->covered_wagon_list;
  while (wagon != NULL) {
    //printf("DEBUG::Deleted a wagon: %s\n", wagon->name);
    covered_wagon_t *next_wagon = wagon->next_covered_wagon;
    free(wagon->name);
    free(wagon);
    wagon = next_wagon;
  }

  /* Remove the fort from the list and update the connecting pointers */

  if (fort->prev_fort != NULL) {
    fort->prev_fort->next_fort = fort->next_fort;
  }
  if (fort->next_fort != NULL) {
    fort->next_fort->prev_fort = fort->prev_fort;
  }

  free(fort->name);

  if (fort->prev_fort == NULL) {
    *fort_ptr = fort->next_fort;
  }
  else {
    *fort_ptr = fort->prev_fort;
  }

  free(fort);

  /* Set the fort list pointer to the head of the list */

  while ((*fort_ptr)->prev_fort != NULL) {
    *fort_ptr = (*fort_ptr)->prev_fort;
  }
} /* demolish_fort() */

/*
 * Overrun Forts - Searches through the list of forts for any forts that have
 * an overrun_by_bandits value greater than 0 and demolishes it, deallocating
 * all wagons, resources, and removing it from the trail and returns the number
 * of forts that were overrun by bandits
 */

int overrun_forts(fort_t **head_ptr) {
  assert(head_ptr != NULL);
  assert(*head_ptr != NULL);

  /* Set the pointer to the list of forts to the head */

  while ((*head_ptr)->prev_fort != NULL) {
    *head_ptr = (*head_ptr)->prev_fort;
  }

  int overrun_count = 0;
  fort_t *curr = *head_ptr;
  while (curr != NULL) {
    fort_t *next = curr->next_fort;
    if (curr->overrun_by_bandits != 0) {

      /* Adjust next and previous pointers so nothing points to this fort */

      if (curr->prev_fort != NULL) {
        curr->prev_fort->next_fort = curr->next_fort;
      }
      else {
        *head_ptr = curr->next_fort;
      }
      if (curr->next_fort != NULL) {
        curr->next_fort->prev_fort = curr->prev_fort;
      }

      /* Free the resources associated with the fort */

      resource_t *res = curr->resource_list;
      while (res != NULL) {
        resource_t *temp = res;
        res = res->next_resource;
        free(temp);
      }

      /* Free the wagons associated with the fort */

      covered_wagon_t *wagon = curr->covered_wagon_list;
      while (wagon != NULL) {
        covered_wagon_t *temp = wagon;
        wagon = wagon->next_covered_wagon;
        free(temp->name);
        free(temp);
      }

      /* Free the fort itself and increment the count of forts overrun */

      free(curr->name);
      free(curr);
      overrun_count++;
    }
    curr = next;
  }
  return overrun_count;
} /* overrun_forts() */

/*
 * Manifest Destiny - Find the chosen wagon in the chosen fort's list and
 * check that it exists. Then start the wagon's journey by looping through
 * each previous fort from this current fort (travelling westward) until the
 * west most fort. The wagon only makes the journey if it has enough water,
 * food, and medicine supplies to travel the distance from the current fort
 * to the nearest west fort. If it has enough supplies, remove it from the
 * current fort's wagon list, add it to the new fort's list, collect the
 * resources from the new fort as long as it hasn't been overrun by bandits,
 * and then add the distance travelled to total miles which will be the return
 * value. Then update the fort list's pointers to handle the next loop
 * iteration. If the wagon's last fort is overrun by bandits, then the return
 * value is eaten by sasquatch.
 */

float manifest_destiny(fort_t **current_fort_ptr, char *wagon_name) {
  assert(current_fort_ptr != NULL);
  assert(*current_fort_ptr != NULL);
  assert(wagon_name != NULL);

  fort_t *current_fort = *current_fort_ptr;
  covered_wagon_t *wagon = NULL;

  printf("Starting journey for wagon: %s from fort: %s\n", wagon_name, current_fort->name);

  /* Find the wagon in the current fort's list */

  covered_wagon_t *iter = current_fort->covered_wagon_list;
  while (iter) {
    if (strcmp(iter->name, wagon_name) == 0) {
      wagon = iter;
      break;
    }
    iter = iter->next_covered_wagon;
  }

  if (wagon == NULL) {
    printf("Error: Wagon %s not found at fort %s\n", wagon_name, current_fort->name);
    return NO_SUCH_WAGON;
  }

  float total_miles = 0;

  /* Remove the wagon from the current fort's list */

  if (wagon->prev_covered_wagon) {
    wagon->prev_covered_wagon->next_covered_wagon = wagon->next_covered_wagon;
  }
  else {
    current_fort->covered_wagon_list = wagon->next_covered_wagon;
  }
  if (wagon->next_covered_wagon) {
    wagon->next_covered_wagon->prev_covered_wagon = wagon->prev_covered_wagon;
  }

  wagon->next_covered_wagon = NULL;
  wagon->prev_covered_wagon = NULL;

  /* Simulate the journey */

  while (current_fort->next_fort != NULL) {
    fort_t *next_fort = current_fort->next_fort;

    /* If current fort is not overrun, collect resources */

    if (current_fort->overrun_by_bandits == 0) {

      /* Temporarily insert wagon in fort so collect_resources can find it */

      if (current_fort->covered_wagon_list == NULL) {
        current_fort->covered_wagon_list = wagon;
        wagon->prev_covered_wagon = NULL;
        wagon->next_covered_wagon = NULL;
      }
      else {
        wagon->next_covered_wagon = current_fort->covered_wagon_list;
        current_fort->covered_wagon_list->prev_covered_wagon = wagon;
        current_fort->covered_wagon_list = wagon;
        wagon->prev_covered_wagon = NULL;
      }
      collect_resources(current_fort, wagon->name);

      printf("DEBUG::Collected resources\n");

      /* Remove wagon again before traveling */

      if (wagon->prev_covered_wagon) {
        wagon->prev_covered_wagon->next_covered_wagon =
          wagon->next_covered_wagon;
      }
      else {
        current_fort->covered_wagon_list = wagon->next_covered_wagon;
      }
      if (wagon->next_covered_wagon) {
        wagon->next_covered_wagon->prev_covered_wagon =
          wagon->prev_covered_wagon;
      }
      wagon->next_covered_wagon = NULL;
      wagon->prev_covered_wagon = NULL;
    }

    /* Compute travel distance */

    int int_distance = sqrt(pow((current_fort->distance_north -
                        next_fort->distance_north), 2) +
                        pow((current_fort->distance_west -
                        next_fort->distance_west), 2));

    /* Compute required resources */

    float water_cost = (WATER_PER_AD_PER_DIS * wagon->num_adults +
                        WATER_PER_CH_PER_DIS * wagon->num_children) *
                        int_distance;
    float food_cost = (FOOD_PER_AD_PER_DIS * wagon->num_adults +
                       FOOD_PER_CH_PER_DIS * wagon->num_children) *
                       int_distance;
    float medicine_cost = (MEDICINE_PER_AD_PER_DIS * wagon->num_adults +
                           MEDICINE_PER_CH_PER_DIS * wagon->num_children) *
                           int_distance;
    printf("Attempting to move to fort: %s | Distance: %d miles\n", next_fort->name, int_distance);
    printf("Current reserves: Water=%.1f, Food=%.1f, Medicine=%.1f\n", wagon->water_reserves, wagon->food_reserves, wagon->medicine_reserves);
    printf("Costs: Water=%.1f, Food=%.1f, Medicine=%.1f\n", water_cost, food_cost, medicine_cost);
    if ((wagon->water_reserves < water_cost) ||
        (wagon->food_reserves < food_cost) ||
        (wagon->medicine_reserves < medicine_cost)) {
      printf("Not enough resources! Stopping journey at fort: %s\n", current_fort->name);
      break;
    }

    /* Deduct travel costs */

    wagon->water_reserves -= water_cost;
    wagon->food_reserves -= food_cost;
    wagon->medicine_reserves -= medicine_cost;
    total_miles += int_distance;

    printf("Successfully moved to fort: %s | Total miles: %.1f\n", next_fort->name, total_miles);

    /* Insert wagon into next fort's wagon list in alphabetical order */

    covered_wagon_t **head = &(next_fort->covered_wagon_list);
    if ((*head == NULL) || (strcmp(wagon->name, (*head)->name) < 0)) {
      wagon->next_covered_wagon = *head;
      if (*head) {
        (*head)->prev_covered_wagon = wagon;
      }
      *head = wagon;
      wagon->prev_covered_wagon = NULL;
    }
    else {
      covered_wagon_t *curr_w = *head;
      while ((curr_w->next_covered_wagon) &&
             (strcmp(wagon->name, curr_w->next_covered_wagon->name) >= 0)) {
        curr_w = curr_w->next_covered_wagon;
      }
      wagon->next_covered_wagon = curr_w->next_covered_wagon;
      if (curr_w->next_covered_wagon) {
        curr_w->next_covered_wagon->prev_covered_wagon = wagon;
      }
      curr_w->next_covered_wagon = wagon;
      wagon->prev_covered_wagon = curr_w;
    }

    current_fort = next_fort;

    /*
     * Remove wagon from next fort for the next iteration (simulate in-transit)
     */

    if (wagon->prev_covered_wagon) {
      wagon->prev_covered_wagon->next_covered_wagon = wagon->next_covered_wagon;
    }
    else {
      current_fort->covered_wagon_list = wagon->next_covered_wagon;
    }
    if (wagon->next_covered_wagon) {
      wagon->next_covered_wagon->prev_covered_wagon = wagon->prev_covered_wagon;
    }
    wagon->next_covered_wagon = NULL;
    wagon->prev_covered_wagon = NULL;
  }

  /* Finally, insert wagon back into the current fort's wagon list */

  covered_wagon_t **head = &(current_fort->covered_wagon_list);
  if ((*head == NULL) || (strcmp(wagon->name, (*head)->name) < 0)) {
    wagon->next_covered_wagon = *head;
    if (*head != NULL) {
      (*head)->prev_covered_wagon = wagon;
    }
    *head = wagon;
    wagon->prev_covered_wagon = NULL;
  }
  else {
    covered_wagon_t *curr_w = *head;
    while ((curr_w->next_covered_wagon) &&
           (strcmp(wagon->name, curr_w->next_covered_wagon->name) >= 0)) {
      curr_w = curr_w->next_covered_wagon;
    }
    wagon->next_covered_wagon = curr_w->next_covered_wagon;
    if (curr_w->next_covered_wagon) {
      curr_w->next_covered_wagon->prev_covered_wagon = wagon;
    }
    curr_w->next_covered_wagon = wagon;
    wagon->prev_covered_wagon = curr_w;
  }
  printf("Journey ended at fort: %s | Total miles traveled: %.1f\n", current_fort->name, total_miles);
  *current_fort_ptr = current_fort;
  if (current_fort->overrun_by_bandits != 0) {
    return EATEN_BY_SASQUATCH;
  }
  printf("DEBUG::Total Miles = %f\n", total_miles);
  return total_miles;
} /* manifest_destiny() */

/*
 * Unmanifest Destiny - Reverse the list of forts so that the east most fort
 * is the head of the list and the west most fort is at the end setting up
 * the return journey for a wagon back east
 */

void unmanifest_destiny(fort_t **fort_ptr) {
  assert(fort_ptr != NULL);
  assert(*fort_ptr != NULL);

  while ((*fort_ptr)->prev_fort != NULL) {
    *fort_ptr = (*fort_ptr)->prev_fort;
  }

  /* Reverse the order of the fort list and update the head pointer */

  fort_t *temp = NULL;
  fort_t *curr = *fort_ptr;

  while (curr != NULL) {
    temp = curr->prev_fort;
    curr->prev_fort = curr->next_fort;
    curr->next_fort = temp;
    curr = curr->prev_fort;
  }

  if (temp != NULL) {
    *fort_ptr = temp->prev_fort;
  }
} /* unmanifest_destiny() */
